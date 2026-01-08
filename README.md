# Custom Network Proxy Server

## 1. Introduction

This project implements a **custom forward proxy server** designed to demonstrate fundamental systems and networking concepts through a clean, modular, and extensible codebase. The proxy operates over TCP, processes HTTP traffic, and applies configurable policies such as request filtering, authentication, and logging.

The primary goal of this project is **correctness and clarity of design**, rather than full protocol coverage. The implementation emphasizes structured concurrency, modular separation of concerns, and real-world development practices such as configuration-driven behavior and documented testing.

---

## 2. What Is a Proxy Server?

A proxy server is an intermediary system that sits between a client and a destination server. Instead of connecting directly to the destination, the client sends its requests to the proxy, which then forwards them on the client’s behalf and relays the responses back.

In practice, proxy servers are used for:

* Access control and authentication
* Traffic filtering and monitoring
* Logging and auditing
* Performance optimization (via caching)
* Network abstraction and policy enforcement

This project focuses on the **forward proxy** model, where the proxy acts on behalf of the client.

---

## 3. About This Proxy Server

This proxy server is a **TCP-based forward HTTP proxy** built to showcase how real-world network services are structured internally. It supports concurrent clients, inspects and filters requests before forwarding them, and logs all relevant activity for observability.

### Key Capabilities

* Accepts HTTP client requests over TCP
* Handles multiple concurrent client connections
* Parses and forwards HTTP requests and responses
* Enforces domain/IP-based blocking rules
* Supports username/password authentication
* Logs request metadata and proxy decisions
* Supports graceful shutdown via signal handling
* Designed for extensibility (HTTPS tunneling, caching, etc.)

The proxy intentionally avoids implementing the full HTTP/1.1 state machine in order to keep the system understandable and focused.

---

## 4. Project Structure Overview

The repository is organized to clearly separate responsibilities and improve maintainability:

```
proxy-project/
├─ src/                # Core source files
├─ include/            # Header files (interfaces and declarations)
├─ config/             # Configuration files
│  ├─ blocked_domains.txt
│  ├─ auth.txt
│  └─ server.conf
├─ tests/              # Testing scripts and commands
├─ docs/               # Documentation files
│  ├─ design.md
│  └─ testing.md
├─ Makefile
└─ README.md
```

This structure ensures that networking logic, configuration handling, authentication, and testing remain cleanly separated.

---

## 5. Configuration Files

The proxy behavior is controlled using plain-text configuration files located in the `config/` directory.

### Available Configuration Files

* **`blocked_domains.txt`**

  * Lists domains or IPs that should be blocked
  * One entry per line
  * Used by the filtering module

* **`auth.txt`**

  * Stores valid proxy usernames and passwords
  * Used for client authentication

* **`server.conf`**

  * Defines server-level settings such as:

    * Listening port
    * Log file paths
    * Feature-related configuration

Configuration files allow behavior changes without recompiling the code.

---

## 6. Build Instructions

The project includes a **Makefile** for simplified compilation.

### Build the Proxy Server

```bash
make
```

This command compiles all source files and produces the proxy server executable.

---

## 7. Running and Testing (Overview)

The proxy server can be tested in multiple ways:

* Using `curl` from the terminal
* Running automated test scripts from the `tests/` directory
* Configuring system or browser proxy settings

Detailed step-by-step testing instructions, example commands, and expected behavior are documented separately.

➡️ **Refer to `docs/testing.md` for complete testing guidance.**

---

## 8. Documentation References

For detailed explanations and deeper technical insight, refer to the following documents:

* **Design and Architecture**

  * `docs/design.md`
  * Describes the internal architecture, concurrency model, data flow, and design decisions.

* **Testing Guide**

  * `docs/testing.md`
  * Explains how to test the proxy using terminal commands, automated scripts, and browser/system proxy settings.

These documents are intended to keep the README concise while still providing complete technical coverage.

---

## 9. Demonstration

### Demo Video

A short demo video demonstrating proxy usage, request forwarding, authentication behavior, and filtering will be provided here: [Demo Video](https://youtu.be/HhjjpOQaifA)

### Screenshots

Screenshots demonstrating:

* Testing Commad Sample
  
  ![Testing Commad Sample](screenshots/Testing_Commad_Sample.png)
* Terminal View
  
  ![Terminal_View](screenshots/Terminal_View.png)
* Result of Example on Terminal
  
  ![Result_of_Example_on_Terminal](screenshots/Result_of_Example_on_Terminal.png)
* Result of Example on Browser
  
  ![Result_of_Example_on_Browser](screenshots/Result_of_Example_on_Browser.png)

---

## 10. Limitations

This proxy server is intentionally limited in scope to maintain clarity and simplicity.

Known limitations include:

* No full HTTP/1.1 connection reuse (keep-alive)
* No chunked transfer decoding
* No TLS inspection (HTTPS payloads are not decrypted)
* One request–response cycle per connection
* Thread-per-connection model may not scale to very high traffic loads

These limitations are acceptable within the project’s educational and demonstrative objectives.

---

## 11. Future Enhancements

The modular design allows the following enhancements to be added with minimal refactoring:

* HTTPS CONNECT tunneling with bidirectional streaming
* Response caching with eviction policies (e.g., LRU)
* Thread pool or event-driven concurrency model
* Advanced filtering rules (wildcards, regex-based matching)
* Log rotation and metrics collection
* Improved HTTP compliance and protocol robustness

---

## Conclusion

This project provides a clear and practical implementation of a forward proxy server, emphasizing systems programming fundamentals such as socket I/O, concurrency, configuration-driven behavior, and modular design. It serves both as a functional proxy and as a strong foundation for further experimentation and extension.
