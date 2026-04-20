## REACT AGENTS Reason -> Action -> Observation

Instead of just answering directly, the agent follows this cycle:

Thought → Action → Observation → Thought → ... → Final Answer

Thought (Reasoning): Model thinks about what to do next
Action: Calls a tool (search, calculator, API, database, etc.)
Observation: Gets result from the tool
Repeats until it reaches the final answer


## GuardRails -> input & output guard rails

Without guardrails → agents can:

Hallucinate
Call wrong tools
Leak sensitive data
Loop infinitely

1. Input Guardrails       → Filter incoming data
2. Output Guardrails      → Validate responses


## Handoff 

In the OpenAI Agents SDK, a handoff is when one agent transfers control of the task to another agent because that second agent is better suited to handle it.


## Agents in Market

LangGraph → Structured, stateful workflows (like a graph)
You need full control over flow
Complex pipelines (RAG + validation + retry)
Want deterministic + agentic mix

CrewAI → Team of agents with roles
Task needs collaboration
Creative workflows
Business process simulation


OpenAI Agents SDK → Production-ready agents with tools, guardrails, handoffs
Building real-world apps
Need reliability + safety
API integrations (DB, email, etc.)

AutoGen → Agents talking to each other (research-style)
Experimenting with multi-agent reasoning
Research / prototypes
Complex problem solving via discussion

n8n → No/low-code automation (Zapier-like but powerful)
CRM Automation
You want no-code / low-code
Automating business workflows
Connecting APIs + AI

ADK - Agents development Kit
Google ADK (Agent Development Kit) is a framework to build AI agents integrated deeply with Google ecosystem + Gemini models.



# Major Protocols in Agentic Systems

1. 🧩 MCP (Model Context Protocol)
👉 Model Context Protocol

Standardizes how:
LLMs connect to tools
LLMs access external data

2. 🤝 A2A (Agent-to-Agent Protocol)
👉 Agent-to-Agent Protocol

Agents communicate with each other
Share tasks, results, context

4. 📡 JSON-RPC / REST (Underlying Protocols) Remote Procedure Call
👉 JSON-RPC  -> Function call
JSON-RPC = a lightweight protocol to call functions on a remote server using JSON

👉 REST ( Representation State Transfer) -> Resource-based

Traditional protocols used under the hood:
API communication
Tool execution


## Major news and Latest techs in AI

AUTONOMOUS AGENTS
Reverse Engineering AI Systems

NEWS - 
Anthropic accidentally leaked ~500,000+ lines of source code of its AI tool Claude Code
Cause:
👉 A packaging mistake (debug/source-map file exposed)

NEWS -
🏢 Big Tech War (Google, Microsoft, OpenAI, China)
Key moves:
Google → Deep Gemini integration across apps
Microsoft → $50B AI investment globally
Xiaomi → $8.7B AI investment + own models
Alibaba → targeting huge AI/cloud revenue

👉 This is now:
💥 AI = global arms race

