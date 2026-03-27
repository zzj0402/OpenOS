# OpenOS 🌐
The Open Source Agentic Operating System: LLM as CPU, Agents as Processes.

## 🧩 The Vision
Traditional operating systems were designed to manage hardware for humans. OpenOS is designed to manage intelligence for agents.

In a world where LLMs are the new "compute" and autonomous agents are the new "processes," we need more than just scripts—we need a kernel. OpenOS provides the essential infrastructure to schedule, isolate, and orchestrate agentic workflows with the reliability of a Linux kernel and the empathy of a collaborative partner.

## ✨ Core Pillars
### 1. The Cognitive Kernel
LLM Scheduling: Fair-share scheduling for concurrent agent requests to prevent rate-limit starvation.

Context Memory Management: Sophisticated "swapping" of agent state. When an agent is idle, its context is compressed and stored; when it "wakes," it resumes exactly where it left off.

Process Isolation: Every agent runs in a secure sandbox. If one agent encounters a logic loop, the system remains stable.

### 2. Secure Tooling (The "Agentic SDK")
MCP Integration: Native support for the Model Context Protocol to connect agents to any data source or API securely.

WASM Sandboxing: Execute Python or Bash scripts in a hardened WebAssembly environment.

Secret Zeroization: Enterprise-grade management of API keys and sensitive credentials.

### 3. Empathy-First Communication (NVC)
OpenOS isn't just about efficiency; it's about connection.

Giraffe Protocol: An optional middleware that translates "Jackal" (aggressive/judgmental) agent outputs into "Giraffe" (needs/observations-based) language for better multi-agent cooperation.

Conflict Resolution: Built-in mediation logic for when two agents have competing resource requirements or conflicting goals.

## 🚀 Running with Docker
OpenOS is designed to run gracefully on top of the Linux kernel. To run the C prototype simulation using Docker, execute the following commands in the root of the repository:

```bash
# Build the Docker image
docker build -t openos .

# Run the OpenOS simulation
docker run --rm openos
```
