# Contributing to Veil

Thanks for your interest in contributing.

Veil is an early-stage C++ project. Architecture and protocol details are still evolving, so small, reviewable contributions are especially valuable.

## Before opening a change

1. Read `README.md` and `PHILOSOPHY.md`.
2. Check existing issues and discussions for related work.
3. For substantial architectural changes, open a discussion before implementing a large patch.
4. Never commit credentials, private keys, personal data, or real user databases.

## Development setup

The primary development environment is NixOS with `nix-shell`.

```bash
nix-shell
cmake -S . -B build -G Ninja
cmake --build build
```

## C++ conventions

- Target C++20.
- Prefer clear names and small functions.
- Keep CLI presentation separate from core application logic.
- Hide platform-specific socket and secure-storage code behind interfaces.
- Avoid undefined behavior and unsafe casts.
- Validate all data received from the network.
- Do not serialize raw C++ structs directly onto the wire.
- Do not implement custom cryptographic primitives.

## Commit messages

Use concise, descriptive messages:

```text
feat(cli): add command router
fix(parser): reject empty command names
docs(protocol): clarify frame length
test(storage): cover corrupted database
```

## Pull requests

A useful pull request explains:

- What changed and why
- How it was tested
- Protocol or compatibility impact
- Security implications, if any
- Documentation updates, where needed

Keep unrelated refactoring out of feature patches when possible.

## Security-sensitive changes

Changes involving authentication, cryptography, key storage, network framing, or account recovery require extra scrutiny. Do not claim a feature is secure merely because it uses a cryptographic library. Explain the threat model and assumptions.
