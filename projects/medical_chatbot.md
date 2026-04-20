#  Medical Chatbot

# First tell the problem statement

# Uniqueness of the project

# My role

# What inspired you to create this project

# project working & Tech Stack

# What makes your project Unique

# What challenges do you faced making this project & how did you overcome it ? 


1. Problem Statement
The Problem Statement is that the health related information is hard to acess quickly  and exsiting medical chatbots give generic answer which are not grounded and often vague.
So i build an Medical Chatbot that answer health realted question only using the trusted medical documents, and without any hallucination.

2. Uniqueness of the Project
This project is uses the actual medical encyclopedia, not generic internet content.
It uses a structured RAG pipeline , so answers are grounded instead of random web data. and before giving resposnse it checks for model hallucination , answer relvance and also implements a guardrail.


3. My Role
I built this project end-to-end.
I designed the RAG workflow.
And i Also Deployed It on EC2 Machine using Docker and Github Actions CICD.


4. What Inspired You to Create This Project
During my learning of LLMs and RAG, i realized medical chatbots are the most critical type of chatbots that must use context based answer and not generic. As people struggle to get relevant information about disease and medicines i made this chatbot so they can get faster acess to the relevant information that is grounded in the medical encyclopedia.

5. Project Working & Tech Stack

How It Works (Flow):
1. Data Ingestion & Indexing (Offline Phase)

This phase prepares the knowledge base.

I started by loading a medical dataset containing disease information and symptoms.
Then I performed chunking, where large documents were split into smaller, meaningful text chunks to improve retrieval accuracy.
Each chunk was converted into vector embeddings using an embedding model.
Finally, these embeddings were stored in a vector database (Pinecone) for efficient similarity search.

👉 Goal: Make medical knowledge searchable in semantic form.

2. Query Processing & Routing

This phase handles user input intelligently.

When a user submits a query, it first goes through a router module.
The router decides:
Whether the query can be answered from the internal knowledge base (RAG)
Or if it requires external web search

👉 Goal: Avoid unnecessary retrieval and improve response relevance.

3. Retrieval & Query Enhancement

If retrieval is needed:

The system performs semantic search in Pinecone to fetch the most relevant chunks.
A relevance grading step checks if the retrieved documents are actually useful.
If the documents are not relevant:
The system rewrites/enhances the user query using an LLM
Then retries retrieval with the improved query

👉 Goal: Ensure high-quality context before generation.

4. Response Generation (LLM Layer)
Once relevant documents are available, they are passed along with the query to the LLM.
The LLM generates a context-aware medical response based only on retrieved knowledge.

👉 Goal: Grounded, factual answer generation.

5. Post-Processing & Safety Layer
The generated response goes through a hallucination check to verify factual consistency with retrieved documents.
Then a guardrail layer is applied to:
Prevent unsafe or misleading medical advice
Ensure ethical and controlled responses
HIPAA & GIDPR

HIPAA (Health Insurance Portability and Accountability Act)
A U.S. law focused on protecting patient health information (PHI)

GDPR (General Data Protection Regulation)
A European Union regulation for personal data protection.

👉 Goal: Safe, reliable medical assistance.


Tech Stack:
Backend: Langgraph ( State Machine)
Vector DB: Pinecone 384-dim embeddings
Embeddings: sentence-transformers/all-MiniLM-L6-v2
UI: Streamlit
Deployment: Docker, GitHub Actions, AWS (EC2, ECR)


6. What Makes Your Project Unique
Router
Document Relevance/Query Enhancer
Hallucination Check
Guardrails


7. Challenges & How You Overcame Them
First problem is Hallucination , as LLMS often hallucinate on data , that is why i Set the temperature to 0.2
so LLM will always give relevant answers and force model to use knowledge from knowledge base

At the time of deployment , i dont had the knowdge of Deployment when i was buildign this project , thus it was a major hurdle , but i learned the Deployment through youtube videos and practicing  , thus i sucessfully deployed the application