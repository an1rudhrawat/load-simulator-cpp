# C++ HTTP Load Simulator

A multi-threaded HTTP load simulator built in **Modern C++17** to explore systems programming, TCP/IP networking, concurrency, and performance benchmarking. The project emphasizes clean architecture, thread-safe design, and incremental software engineering practices instead of relying on external networking libraries.

> **Status:** Version 3 Complete

---

## Overview

This project simulates multiple concurrent clients sending HTTP requests to a target server at a configurable request rate. It measures request latency, throughput, and success rate while maintaining a modular and extensible architecture.

The simulator was developed from scratch using POSIX sockets and the C++ Standard Library to gain a deeper understanding of networking, threading, synchronization, and performance measurement.

---

## Features

### Networking

* DNS resolution using `getaddrinfo()`
* IPv4/IPv6 support (`AF_UNSPEC`)
* TCP socket communication
* HTTP/1.1 GET requests
* Complete response reception
* Partial-send handling to ensure full request transmission

### Concurrency

* Multi-threaded client simulation using `std::thread`
* Shared DNS results across threads
* Thread-safe statistics collection using `std::mutex`
* Safe resource management and socket cleanup

### Benchmarking

* Configurable number of client threads
* Configurable benchmark duration
* Configurable requests-per-second per thread
* Request rate limiting
* Average, minimum, and maximum latency
* Throughput calculation
* Success and failure tracking

### Software Engineering

* Modular project structure
* Separation of responsibilities (`main()`, `runClient()`, `sendSingleRequest()`, `Statistics`)
* Modern C++17 practices
* Built using CMake

---

## Project Structure

```text
load-simulator-cpp/
│
├── include/
│   ├── client.h
│   ├── config.h
│   └── stats.h
│
├── src/
│   ├── client.cpp
│   ├── main.cpp
│   └── stats.cpp
│
├── build/
├── results/
├── CMakeLists.txt
└── README.md
```

---

## Architecture

```text
main()
│
├── Create benchmark configuration
├── Resolve DNS once
├── Launch worker threads
├── Wait for completion
└── Print benchmark summary

runClient()
│
├── Benchmark timer
├── Request scheduler
└── Repeatedly execute sendSingleRequest()

sendSingleRequest()
│
├── Create socket
├── Connect to server
├── Send HTTP request
├── Receive response
├── Measure latency
├── Update statistics
└── Close socket
```

---

## Technologies Used

* C++17
* POSIX Sockets
* CMake
* `std::thread`
* `std::mutex`
* `std::chrono`

---

## Example Output

```text
========== Load Test Summary ==========

Successful Requests : 20
Failed Requests     : 0
Total Requests      : 20
Success Rate        : 100%

Minimum Latency     : 18.38 ms
Average Latency     : 28.40 ms
Maximum Latency     : 83.77 ms

Throughput          : 4 req/sec
```

---

## Future Improvements

* Latency percentiles (P50, P90, P95, P99)
* Median and standard deviation
* HTTP Keep-Alive
* HTTPS support
* RAII socket wrapper
* Thread pool implementation
* CSV/JSON result export
* Connection pooling
* Improved CLI and configuration support

---

## Learning Outcomes

This project strengthened practical knowledge of:

* TCP/IP networking
* HTTP protocol
* Concurrent programming
* Synchronization and thread safety
* Resource ownership (RAII concepts)
* Performance benchmarking
* Modern C++ software architecture

---

## Disclaimer

This project is intended for educational purposes and for benchmarking systems that you own or are explicitly authorized to test.
