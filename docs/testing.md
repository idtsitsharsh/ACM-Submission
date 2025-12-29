# Testing Documentation

## 1. Purpose of This Document

This document describes how to test and validate the functionality of the custom network proxy server.
It focuses on **practical execution and observation**, demonstrating correct behavior using terminal commands, automated test scripts, and browser-based proxy configuration.

---

## 2. Test Environment and Assumptions

* Operating System: Linux (tested on Ubuntu / WSL)
* Compiler: `g++` with C++17 support
* Proxy Address: `127.0.0.1`
* Proxy Port: `9909`
* Authentication: Enabled (Basic Proxy Authentication)
* Logging: Enabled (logs written to `logs/proxy.log`)
* Proxy is already built and running before executing tests

---

## 3. Running the Proxy Server

Before running any tests, start the proxy server.

### Steps

1. Build the project:

   ```bash
   make
   ```
2. Start the proxy:

   ```bash
   ./main
   ```

### Expected Behavior

* Server starts listening on the configured port
* Terminal displays a message indicating the listening state
* Proxy is ready to accept client connections

---

## 4. Manual Testing via Terminal (curl)

Manual testing allows direct inspection of proxy behavior using `curl`.

### 4.1 Authenticated HTTP Requests

Example:

```bash
curl -x localhost:9909 -U username:password http://example.com -v
```

Expected result:

* Request is forwarded successfully
* Response content is returned to the client
* Request is logged as **ALLOWED**

---

### 4.2 Authenticated HTTPS Requests

Example:

```bash
curl -x localhost:9909 -U username:password https://www.google.com -v
```

Expected result:

* Proxy handles the CONNECT request
* TLS traffic is tunneled transparently
* Secure website loads correctly

---

### 4.3 Blocked Domain Test

If a domain is listed in the blocklist configuration:

```bash
curl -x localhost:9909 -U username:password http://blocked-domain.com -v
```

Expected result:

* Proxy returns **HTTP 403 Forbidden**
* Request is logged as **BLOCKED**

---

### 4.4 Missing Authentication Test

Example:

```bash
curl -x localhost:9909 http://example.com -v
```

Expected result:

* Proxy returns **HTTP 407 Proxy Authentication Required**
* Client is prompted to provide credentials

---

## 5. Automated Testing Using Test Scripts

The project includes automated test scripts located in the `tests/` directory.

### 5.1 Test Scripts Overview

* `run_tests.sh`

  * Prompts the user for proxy credentials
  * Exports credentials as environment variables
  * Executes all test commands sequentially

* `test_commands.sh`

  * Contains predefined `curl` commands
  * Covers HTTP, HTTPS, blocked domains, delayed responses, and authentication failures

---

### 5.2 Running the Automated Tests

Steps:

```bash
cd tests
./run_tests.sh
```

User interaction:

* Enter proxy username
* Enter proxy password

---

### 5.3 Covered Test Scenarios

The automated tests validate:

* HTTP request forwarding
* HTTPS request tunneling
* Delayed server responses
* Blocked domain enforcement
* Authentication enforcement (407 responses)

All test outputs are displayed directly in the terminal.

---

## 6. Browser-Based Testing (System Proxy)

The proxy can also be tested using a web browser.

### Configuration

* Proxy IP: `127.0.0.1`
* Proxy Port: `9909`

### Observations

* Browser prompts for proxy credentials
* Multiple background requests are generated automatically
* Requests appear as ALLOWED or BLOCKED based on configuration

Note: Modern browsers generate many background requests for a single webpage (fonts, scripts, analytics, extensions), resulting in multiple log entries.

---

## 7. Log Verification

* All requests handled by the proxy are logged to:

  ```
  logs/proxy.log
  ```
* Each log entry includes:

  * Timestamp
  * Client IP
  * Destination host and port
  * Request line
  * Action (ALLOWED / BLOCKED)
  * Response size

Log files can be used to verify proxy behavior during all testing methods.

---

## 8. Summary of Testing Methods

The proxy server can be tested using:

* Manual terminal-based testing with `curl`
* Automated test execution using provided shell scripts
* Browser-based testing via system proxy configuration

These methods collectively demonstrate correct forwarding, filtering, authentication, and logging behavior.
