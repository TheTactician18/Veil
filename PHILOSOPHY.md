# Veil Philosophy

> Privacy is not a feature. It is the architecture.

Veil is built around a simple idea: communication software should minimize unnecessary trust and give users meaningful control over identity and data.

## Core principles

1. **Simplicity over complexity** — every subsystem must justify its existence.
2. **Modularity over monoliths** — components need clear responsibilities and interfaces.
3. **Transparency over obscurity** — protocols, assumptions, and limitations must be documented.
4. **Privacy by architecture** — minimize collection and exposure rather than relying on policy alone.
5. **Open standards over vendor lock-in** — prefer documented, interoperable formats.
6. **User control over automation** — important identity and privacy choices should be explicit.
7. **Security over convenience** — do not silently weaken security when a safer operation fails.

## Practical consequences

- The server provides identity, authentication, discovery, and connection coordination.
- Personal messages are intended to travel directly between peers.
- The server is not intended to store message history or relay message payloads.
- Private keys remain under the user's control and are never uploaded to the server.
- Public directory visibility is a user-controlled setting.
- Security limitations must be stated honestly.

## What Veil does not promise

Veil does not promise perfect anonymity, protection from a compromised endpoint, or successful direct connectivity on every network. A privacy-focused design must describe its limits as clearly as its goals.
