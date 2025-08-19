# PasswordManagerPro

A minimal, secure, and fast command-line password manager written in C++.

## Features

- **Encrypted Vaults:** All credentials are stored in a single encrypted file using AES-256-GCM via OpenSSL.
- **Master Password Protection:** Vaults are protected by a master password, which is never stored.
- **Simple CLI Interface:** Easily add, retrieve, list, and remove credentials for any service.
- **Cross-Platform:** Works on Linux, Windows (via WSL), and macOS.
- **No Cloud Dependency:** All data is stored locally; you control your secrets.
- **Open Source:** Fully auditable C++ codebase.
- **Minimal Dependencies:** Only OpenSSL and a tiny self-contained JSON parser (replaceable with full nlohmann/json for production).
- **Unit Tested:** Includes basic tests for cryptography and storage.

## Platform & Build Information

PasswordManagerPro is developed and tested primarily on the **Linux operating system**. For Windows users, it is recommended to use **Windows Subsystem for Linux (WSL)** to build and run the project seamlessly. macOS is also supported.

## Usage

```sh
# Initialize or open a vault
pmp init <vault-file>

# Add a new credential
pmp add <vault-file> <service> <username> <password>

# Retrieve credentials for a service
pmp get <vault-file> <service>

# List all stored services
pmp list <vault-file>

# Remove a service
pmp remove <vault-file> <service>
```

You will be prompted for your master password for all operations.

## How PasswordManagerPro Is Better

- **Security First:** Uses strong cryptography (AES-256-GCM, PBKDF2 with 150,000 iterations) and never stores secrets in plaintext.
- **No Vendor Lock-In:** No proprietary formats or cloud sync; your vault is a simple encrypted file.
- **Minimal Attack Surface:** No browser plugins, no background daemons, no telemetry.
- **Transparency:** The code is simple, readable, and easy to audit.
- **Performance:** Loads and saves vaults instantly, even with hundreds of entries.
- **Portability:** Works anywhere C++ and OpenSSL are available.

## Building

```sh
# Linux/macOS (requires CMake and OpenSSL)
cmake -B build
cmake --build build
./build/pmp
```

**Windows users:**
- Install [WSL](https://docs.microsoft.com/en-us/windows/wsl/) and a Linux distribution (e.g., Ubuntu).
- Follow the Linux build instructions inside your WSL environment.

## Testing

```sh
./build/test_crypto
./build/test_storage
```

## Why Choose PasswordManagerPro?

Unlike most password managers, PasswordManagerPro is designed for users who value simplicity, privacy, and control. There are no cloud sync, and no hidden processes. Your secrets are yours alone.
