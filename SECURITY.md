# Security Policy

## Project status

Veil is experimental and under active development. It is **not currently suitable for protecting high-risk or life-critical communications**. Features described in the README may be design goals rather than implemented functionality.

## Reporting a vulnerability

Please do not publish an unpatched vulnerability or weaponized exploit in a public issue.

Until a dedicated security contact is published, use the repository's private vulnerability-reporting feature if it is enabled. Include:

- A concise description of the issue
- Affected component and revision
- Reproduction steps or a proof of concept
- Potential impact
- A suggested mitigation, if known

Do not include real user secrets or private data.

## Areas requiring careful review

- Authentication and session lifecycle
- Public-key authenticity and directory integrity
- Network framing and parser bounds
- End-to-end encryption and key lifecycle
- Recovery phrase and encrypted backup handling
- Operating-system secure-storage integration
- P2P connection establishment and metadata exposure

## Security design notes

- Use established cryptographic libraries and protocols.
- Never store passwords in plaintext.
- Never transmit or store client private keys on the server.
- Enforce strict packet-size limits and validate every network field.
- Treat directory data and peer input as untrusted.
- Do not fall back to plaintext key storage if the OS secure store is unavailable.
- Document metadata that remains visible to the server or peers.

## Disclosure

Please coordinate disclosure with maintainers. Where practical, make a fix available before detailed public disclosure.

## No security guarantee

This document describes project intentions, not a certification or guarantee. Veil has not necessarily undergone an independent security audit.
