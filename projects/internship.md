# Invoice & Purchase Order Analysis System

## Document Router Layer

Routing based on document format (MIME type)

For PDFs & Image - use Azure Document Intelligence
as it understands the document layout and gives structured JSON output.

For Docs - use python-docx library

## Pydantic Schema Layer

from pydantic import BaseModel, Field
from typing import List, Optional

```python

class LineItem(BaseModel):
    item_code: Optional[str] = Field(default=None, description="SKU or product code if available.")
    description: str = Field(description="Exact description of the product or service.")
    quantity: float
    unit_price: float
    total_price: float

class InvoiceSchema(BaseModel):
    reasoning: str = Field(description="Briefly explain how you identified the totals and matched line items from the raw OCR text. Mention any OCR anomalies.")
    invoice_number: str
    vendor_name: str
    total_amount: float
    tax_amount: Optional[float] = Field(default=0.0)
    items: List[LineItem]
    needs_manual_review: bool = Field(description="Set to True if the OCR text is highly garbled, missing critical fields, or if totals do not add up mathematically.")

```

## Structuring Layer

Used Langchain with_structured_output function with GPT-4o LLM

```python
llm = ChatOpenAI(model="gpt-4o", temperature=0)

# ==========================================
# 3. BIND PYDANTIC TO LANGCHAIN
# ==========================================
# Yeh single line of code LangChain ko batati hai ki output humesha 
# InvoiceSchema object ke roop mein aana chahiye.
structured_llm = llm.with_structured_output(InvoiceSchema)

# ==========================================
# 4. EXECUTE AND GET PYDANTIC OBJECT
# ==========================================
raw_text = """
We received an invoice (INV-2026) from TechCorp today. 
They charged us for 2 Laptops at $1000 each (total $2000), 
and 5 Wireless Mice at $50 each (total $250). 
The final total is $2250.
"""

result: InvoiceSchema = structured_llm.invoke(raw_text)

```

## Discrepancy Engine

Use Fuzzy Logic
It uses Levenshtein Distance algo: Calculate karta hai ki kitne insertions, deletions, ya substitutions chahiye strings ko match karne ke liye.


```python
from rapidfuzz import fuzz, process

# ==========================================
# Scenario 1: Minor OCR Spelling Mistakes
# ==========================================
po_vendor = "TechParts Solutions Inc."
# OCR padhte waqt kuch letters miss ho gaye ya extra aa gaye
invoice_vendor_ocr = "TechPart Solution Incc."

# fuzz.ratio dono strings ko directly compare karta hai
# (Dono ko .lower() karna best practice hai case-sensitivity hatane ke liye)
basic_score = fuzz.ratio(po_vendor.lower(), invoice_vendor_ocr.lower())

print(f"Vendor Match Score: {basic_score:.2f}%")
# Output will be around ~93.6% -> High Confidence Match!
```

OR another LLM call with_structured_output

## API layer

/api/v1/analyze

```json

{
  "analysis_id": "anly_892347123",
  "status": "FLAGGED_FOR_REVIEW", 
  "severity": "HIGH",
  "generated_at": "2026-06-28T11:05:00Z",
  "metadata": {
    "vendor_name": "TechParts Solutions Inc.",
    "invoice_number": "INV-2026-897",
    "po_number": "PO-2026-441",
    "invoice_date": "2026-06-15",
    "po_date": "2026-06-01"
  },
  "summary": {
    "total_po_amount": 1200.00,
    "total_invoice_amount": 1350.00,
    "net_variance": 150.00,
    "tolerance_threshold_passed": false,
    "header_issues": [
      "Invoice total exceeds PO total by $150.00",
      "Tax calculations show a mismatch of $15.00"
    ]
  },
  "line_items": [
    {
      "item_code": "SKU-9910",
      "description": "Cloud Hosting Service - Premium",
      "match_method": "EXACT",
      "status": "MATCHED",
      "severity": "NONE",
      "po_data": { "quantity": 2, "unit_price": 150.00, "total": 300.00 },
      "invoice_data": { "quantity": 2, "unit_price": 150.00, "total": 300.00 },
      "variance": 0.0,
      "message": "Item completely matches with original PO."
    },
    {
      "item_code": "SKU-4412",
      "description": "5mm Bolts Heavy Duty Steel",
      "match_method": "FUZZY",
      "status": "PRICE_MISMATCH",
      "severity": "HIGH",
      "po_data": { "quantity": 100, "unit_price": 5.00, "total": 500.00 },
      "invoice_data": { "quantity": 100, "unit_price": 6.50, "total": 650.00 },
      "variance": 150.00,
      "message": "Unit price increased from $5.00 to $6.50 without prior PO amendment."
    },
    {
      "item_code": "UNKNOWN",
      "description": "Wireless Bluetooth Mouse",
      "match_method": "LLM_SEMANTIC",
      "status": "EXTRA_ITEM",
      "severity": "MEDIUM",
      "po_data": null,
      "invoice_data": { "quantity": 1, "unit_price": 40.00, "total": 40.00 },
      "variance": 40.00,
      "message": "This item does not exist in the original Purchase Order."
    }
  ]
}
```

🏗️ The AWS Deployment Architecture
API Gateway & Load Balancing: * AWS API Gateway -> Application Load Balancer (ALB). Frontend (React/Angular) ki saari requests API Gateway par aayengi. Yeh rate-limiting aur security handle karega, aur ALB traffic ko distribute karega.

Compute Layer (The Core):

Amazon EKS (Elastic Kubernetes Service) + Docker + Amazon ECR. FastAPI microservice aur Celery background workers ko Docker containers mein pack karke ECR (Elastic Container Registry) mein push kiya jayega. EKS in containers ko run karega aur load badhne par horizontal scaling (HPA) handle karega.

Message Broker (Asynchronous Queue):

Amazon SQS (Simple Queue Service). OCR aur LLM API calls mein time lagta hai. FastAPI incoming file ko direct SQS queue mein daal degi aur frontend ko 202 Accepted return kar degi. Background workers SQS se message utha kar process karenge.

Database Layer (Polyglot Persistence):

Amazon RDS (PostgreSQL): Structured data (Users, PO metadata, final discrepancies, status flags) ke liye. Financial data mein ACID compliance zaroori hai.

MongoDB (Atlas / EC2): Raw OCR text aur LLM ke unpredictable JSON schemas ko store karne ke liye. Document flexibility yahan best kaam aati hai, especially jab DBA-level optimizations (jaise compound indexing on vendor_id and timestamp) apply kiye jayein taaki query performance fast rahe.

