<div align="center">

<pre>
██╗   ██╗
██║   ██║
╚██╗ ██╔╝
 ╚████╔╝
  ╚═══╝
</pre>

# V E I L

### Privacy is not a feature. It is the architecture.

**An open-source, privacy-focused peer-to-peer messenger for technical communities.**

<br/>

[![Status](https://img.shields.io/badge/status-early%20development-777777?style=for-the-badge)](#project-status)
[![C++](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](#technology)
[![Platform](https://img.shields.io/badge/platform-Linux%20first-333333?style=for-the-badge&logo=linux&logoColor=white)](#roadmap)
[![License](https://img.shields.io/badge/license-AGPL--3.0-lightgrey?style=for-the-badge)](LICENSE)

**[Architecture](Documentation/Architecture/README.md)** &nbsp;·&nbsp;
**[Protocol](Documentation/Protocol/README.md)** &nbsp;·&nbsp;
**[Security](SECURITY.md)** &nbsp;·&nbsp;
**[Contributing](CONTRIBUTING.md)**

</div>

---

<div align="center">

> **LESS TRUST. MORE CONTROL.**
>
> Direct communication. User-owned identity. Transparent design.

</div>

## ◈ Project status

Veil is currently at the **foundation / bootstrap stage**. The repository provides the initial documentation, directory layout, development shell, and a minimal C++ entry point. The CLI shell, network stack, server, cryptographic workflows, and chat functionality are not implemented yet.

## ◈ What is Veil?

**Veil** is an experimental messenger being built for developers, security researchers, CTF players, and technical communities.

Its architecture separates the services needed to find and authenticate users from the path used to deliver personal messages:

- **The Veil server** handles registration, authentication, user discovery, public-key directory records, and connection coordination.
- **Peer-to-peer transport** is intended to carry personal messages directly between users.
- **No message relay** is planned. The server is not intended to store or forward private message payloads.
- **Identity belongs to the user.** A stable user ID is separate from a changeable nickname.
- **Directory visibility is a choice.** Users will be able to decide whether their account appears in the public directory.

> [!IMPORTANT]
> Veil is in early development. This repository describes the intended architecture and roadmap; it does **not** mean every listed feature is implemented or ready for real-world use.

## ◈ At a glance

```text
                         VEIL CLIENT
              ┌─────────────────────────────┐
              │          CLI                │
              │   commands · terminal UI    │
              └──────────────┬──────────────┘
                             │
              ┌──────────────▼──────────────┐
              │          VEIL CORE          │
              │                             │
              │  Identity   Contacts        │
              │  Messaging  Authentication  │
              │  Discovery  Local Storage   │
              └────────┬───────────┬────────┘
                       │           │
          discovery /  │           │ encrypted P2P traffic
          coordination │           │
              ┌────────▼─────┐     │
              │ VEIL SERVER │     │
              │             │     │
              │ Auth        │     │
              │ Directory   │     │
              │ Coordination│    │
              └─────────────┘     │
                                  ▼
                         ┌─────────────────┐
                         │   ANOTHER PEER  │
                         │                 │
                         │  Veil Core      │
                         │  Encrypted chat │
                         └─────────────────┘
```

**Important distinction:** the server remains part of the trust model. It can observe account activity, IP addresses, timestamps, and directory queries. A peer may also learn the other peer's network address. P2P is a transport model, not a promise of anonymity.

## ◈ Design principles

| Principle | In practice |
|:--|:--|
| **Privacy by architecture** | Minimize data exposure instead of relying on promises. |
| **Direct communication** | Prefer peer-to-peer message transport. |
| **User control** | Make identity and visibility choices explicit. |
| **Modularity** | Separate CLI, core, networking, crypto, and storage. |
| **Open standards** | Document formats and protocol behavior. |
| **Transparency** | State security assumptions and limitations clearly. |
| **Simplicity** | Avoid complexity without a concrete purpose. |

More: **[PHILOSOPHY.md](PHILOSOPHY.md)**

## ◈ Planned capabilities

| Component | Goal | Status |
|:--|:--|:--:|
| CLI | Interactive terminal shell | Planned |
| Core | Modular application logic | Planned |
| Identity | Stable user ID and key identity | Designed |
| Discovery | Signed, locally cached user directory | Designed |
| Contacts | Local contact management | Planned |
| Authentication | Nickname + password, no email | Designed |
| P2P | Direct peer connection, no relay | Designed |
| Messaging | End-to-end encrypted messages | Planned |
| Recovery | Encrypted backup + recovery phrase | Designed |
| Secure storage | OS-protected private-key storage | Designed |

*“Designed” means an architectural decision has been discussed; it does not mean the code exists.*

## ◈ Technology

| Area | Planned choice |
|:--|:--|
| Language | C++20 |
| Build | CMake + Ninja |
| Compiler | GCC / Clang |
| Local database | SQLite |
| Cryptographic library | libsodium |
| First target | Linux / NixOS |
| First interface | Interactive CLI |

Cryptography will rely on established libraries and reviewed constructions. Veil will not invent its own cipher or claim production-grade security before appropriate review.

## ◈ Repository map

```text
Veil/
├── Client/
│   ├── CLI/              # Interactive terminal interface
│   ├── Core/             # Application logic
│   ├── Network/          # Transport and socket abstraction
│   ├── Crypto/           # Cryptographic interfaces
│   ├── Storage/          # Local data and secure storage
│   ├── Auth/             # Client authentication flow
│   ├── Messaging/        # Message lifecycle
│   ├── Discovery/        # Directory lookup and cache
│   └── Contacts/         # Local contact book
├── Server/
│   ├── Auth/
│   ├── Discovery/
│   ├── Network/
│   ├── Database/
│   └── Security/
├── Shared/
│   └── VLP/              # Veil Link Protocol
├── Documentation/
│   ├── Architecture/
│   ├── Protocol/
│   ├── Security/
│   └── Tutorials/
├── Tests/
│   ├── Unit/
│   └── Integration/
├── Deployment/
│   ├── NixOS/
│   └── Docker/
├── CMakeLists.txt
├── shell.nix
└── README.md
```

This is the target layout. Empty modules will be added as implementation progresses.

## ◈ Build from source

### Requirements

- Nix with `nix-shell` support, or a manual C++20 toolchain
- GCC or Clang
- CMake
- Ninja

### 1. Clone the repository

```bash
# Replace this URL with the repository clone URL shown by GitHub.
git clone https://github.com/TheTactician18/Veil.git
cd Veil
```

### 2. Enter the development environment

```bash
nix-shell
```

### 3. Configure and compile

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

### 4. Run

```bash
./build/veil
```

At the bootstrap stage, the executable is only a starting point for the CLI. Account services, networking, and messaging are not yet available.

## ◈ Security model & honest limitations

Veil's goal is to protect message **content** with end-to-end encryption while keeping the message payload out of the server's path. This does not make all communication metadata invisible.

- The server can observe client IP addresses, login activity, and directory requests.
- Direct peers may learn each other's network addresses.
- NAT, carrier-grade NAT, firewalls, and restrictive networks can prevent direct connections.
- With no relay fallback, a failed direct connection can mean failed delivery.
- Encryption does not automatically hide timing, traffic volume, or all sender/recipient metadata.
- A compromised or unlocked endpoint can expose messages and keys in use.

Read **[SECURITY.md](SECURITY.md)** before relying on Veil for sensitive communication.

## ◈ Roadmap

```text
[ 0 ] FOUNDATION
      Repository · build system · CLI shell · documentation
       │
       ▼
[ 1 ] CORE
      Command parser · configuration · local storage · identity
       │
       ▼
[ 2 ] INFRASTRUCTURE
      Authentication · signed directory · connection coordination
       │
       ▼
[ 3 ] COMMUNICATION
      Socket abstraction · P2P · VLP framing · encrypted messaging
       │
       ▼
[ 4 ] HARDENING
      Recovery · secure storage · tests · threat-model review
```

Roadmap priorities may change as implementation and testing reveal technical risks.

## ◈ Contributing

Ideas, design reviews, documentation fixes, and code contributions are welcome. Start with **[CONTRIBUTING.md](CONTRIBUTING.md)**.

For suspected vulnerabilities, follow **[SECURITY.md](SECURITY.md)**. Please do not publish exploit details before maintainers have had a chance to investigate.

## ◈ License

Veil is intended to use **GNU Affero General Public License v3.0 (AGPL-3.0)**. The `LICENSE` file should contain the complete, unmodified license text before a public release.

Official text: <https://www.gnu.org/licenses/agpl-3.0.html>

---

<div align="center">

### V E I L

**LESS TRUST. MORE CONTROL.**

<sub>Built in the open. Designed with privacy in mind.</sub>

</div>
