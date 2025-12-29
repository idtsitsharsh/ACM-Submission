# Design and Architecture of the Custom Network Proxy Server

---

## 1. Project Aim and Scope

The aim of this project is to design and implement a **custom forward proxy server** that handles HTTP traffic over TCP while demonstrating core systems and networking concepts. The primary focus is on correctness, modularity, and extensibility rather than full HTTP/1.1 compliance.

The system is designed as a **learning-oriented but production-structured proxy**, capable of handling multiple concurrent clients, applying configurable traffic rules, enforcing authentication, and forwarding requests and responses reliably between clients and destination servers.

### Implemented Features (Scope)

* Forward proxy for HTTP traffic over TCP
* Concurrent handling of multiple client connections
* Parsing and forwarding of HTTP requests and responses
* **Proxy authentication using username and password**
* Domain/IP-based request filtering using configuration files
* Structured logging of proxy activity
* Graceful shutdown using signal handling (SIGINT, SIGTERM)
* Modular architecture designed for future extensions (HTTPS, caching)

Features such as HTTPS CONNECT tunneling and caching are treated as **optional extensions** and are either partially implemented or intentionally left out of scope for simplicity.

---

## 2. High-Level Architecture

At a high level, the proxy server acts as an intermediary between HTTP clients and destination servers. Clients send their requests to the proxy, which authenticates, inspects, filters, forwards, and logs the traffic before relaying responses back to the client.

### Architectural Overview

```
+--------+        +----------------+        +-------------------+
| Client | -----> |  Proxy Server  | -----> | Destination Server |
+--------+        +----------------+        +-------------------+
                     |   |     |
                 Authentication Filtering Logging
```

### Key Characteristics

* The proxy listens on a configurable TCP port.
* Each client connection is handled independently.
* Authentication and request inspection occur before forwarding.
* Responses are streamed back to the client without full buffering.

---

## 3. Internal Component Design

The proxy server is implemented using a **modular design**, where each major responsibility is isolated into its own source and header files. This improves readability, testability, and long-term maintainability.

### Core Components

* **Main Server Module**

  * Initializes configuration, authentication, and logging
  * Sets up the listening socket
  * Accepts incoming client connections
  * Manages server lifecycle and shutdown

* **Connection / Proxy Handler**

  * Handles client–server communication
  * Validates proxy authentication credentials
  * Parses incoming HTTP requests
  * Forwards requests to destination servers
  * Relays responses back to clients

* **HTTP Parsing Module**

  * Extracts HTTP method, request target, and headers
  * Parses `Proxy-Authorization` headers
  * Resolves destination host and port
  * Handles absolute and relative URI formats

* **Authentication Module**

  * Loads valid username–password pairs from configuration
  * Verifies client credentials
  * Rejects unauthorized requests with HTTP 407 responses

* **Filtering Module**

  * Loads blocked domains/IPs from configuration files
  * Canonicalizes hostnames for matching
  * Decides whether a request should be allowed or blocked

* **Logging Module**

  * Records request metadata and proxy actions
  * Writes logs in a consistent, structured format
  * Supports debugging and post-test analysis

* **Configuration Module**

  * Loads runtime configuration (port, paths, rules)
  * Loads authentication credentials
  * Centralizes configurable behavior

* **Signal Handling Module**

  * Captures SIGINT and SIGTERM
  * Enables graceful shutdown
  * Prevents abrupt termination and resource leaks

---

## 4. Concurrency Model

The proxy server uses a **thread-per-connection concurrency model**.

### Model Description

* Each accepted client connection is handled by a separate thread.
* Threads are detached after creation to avoid join overhead.
* This model allows multiple clients to be served concurrently without blocking the main accept loop.

### Rationale

* Simple to implement and reason about
* Suitable for moderate workloads and educational projects
* Clearly demonstrates concurrency and synchronization concepts

### Trade-offs

* Higher memory usage compared to event-driven models
* Less scalable under very high connection counts
* Acceptable given the project’s scope and objectives

---

## 5. Request Processing and Data Flow

The proxy follows a linear and deterministic flow for handling each client request.

### Request Handling Flow

```
Client
  |
  | 1. TCP connection established
  v
Proxy Server
  |
  | 2. Read HTTP request from client socket
  |
  | 3. Parse request line and headers
  |
  | 4. Validate proxy authentication
  |      ├─ Failed → send HTTP 407
  |      └─ Success → continue
  |
  | 5. Extract destination host and port
  |
  | 6. Apply filtering rules
  |      ├─ Blocked → send HTTP 403
  |      └─ Allowed → continue
  |
  | 7. Connect to destination server
  |
  | 8. Forward request bytes
  |
  | 9. Stream response back to client
  |
  |10. Log request metadata
  |
  v
Connection closed
```

### Design Notes

* Authentication is enforced **before** filtering and forwarding.
* The proxy does not assume full headers arrive in a single read.
* Streaming I/O is used to avoid buffering large payloads.
* Connections are closed after a single request–response cycle.

---

## 6. Error Handling Strategy

The proxy includes explicit handling for common network, authentication, parsing, and runtime errors.

### Common Error Scenarios

* Invalid or missing authentication credentials
* Socket creation, bind, or listen failures
* Interrupted system calls (`EINTR`) during `accept`
* Malformed HTTP requests
* DNS resolution or destination connection failures
* Client disconnects during active transfers

### Error Handling Principles

* All system calls are checked for failure.
* On error:

  * Sockets are closed immediately
  * Errors are logged with context
  * The server continues running unless shutdown is requested

---

## 7. Logging Design

Logging is implemented to provide visibility into proxy behavior without excessive verbosity.

### Logged Information

Each log entry includes:

* Timestamp
* Client IP address
* Authentication result
* Destination host and port
* HTTP request line
* Proxy decision (ALLOWED / BLOCKED)
* Bytes transferred (if applicable)

### Design Choices

* Logs are written sequentially to a file
* Logging is synchronous for simplicity
* Log format is consistent for easy inspection

---

## 8. Configuration and Extensibility

The proxy server is designed to be configurable without code changes.

### Configuration Files (`config/`)

* **`auth.txt`**

  * Stores valid username–password pairs
  * One entry per line
* **`blocked_domains.txt`**

  * Blocked domains or IPs
  * One entry per line
* **`server.conf`**

  * Listening port
  * Log file paths
  * General server settings

### Extensibility Considerations

The modular architecture allows straightforward addition of:

* HTTPS CONNECT tunneling
* Response caching
* Advanced authentication mechanisms
* Thread pool or event-driven concurrency models

---

## Conclusion

This design prioritizes clarity, modularity, and correctness while remaining intentionally minimal in protocol complexity. With authentication, filtering, logging, and concurrency cleanly separated, the proxy server provides a strong foundation for understanding and extending core networking and systems programming concepts.