
# GTP-U Tunnel Simulator

A lightweight GTPv1-U tunnel simulator written in C17, inspired by the 3GPP TS 29.281 specification.

This project simulates user-plane communication between a gNodeB and a User Plane Function (UPF) using UDP sockets on the local loopback interface.

## Overview

The project demonstrates fundamental concepts of telecom software development, network programming, binary protocol processing, packet encapsulation, and tunnel management.

```text
gNodeB (Client)                         UPF (Server)
      |                                      |
      |-------- Echo Request -------------->|
      |<------- Echo Response --------------|
      |                                      |
      |-------- G-PDU (TEID + Payload) ----->|
      |                                      |
      |                          Validate Packet
      |                          Lookup TEID
      |                          Update Counters
```

## Features

- GTPv1-U packet encoding and decoding
- GTP-U Echo Request and Echo Response
- G-PDU transmission and reception
- TEID-based tunnel identification
- IPv4 and UDP packet construction
- IPv4 header checksum calculation and validation
- Network Byte Order serialization
- UDP socket programming
- Per-tunnel packet and byte counters
- Invalid packet detection and rejection
- Timestamped event logging
- Automated unit and integration testing
- AddressSanitizer and UndefinedBehaviorSanitizer
- GitHub Actions continuous integration

## Technologies

| Technology | Purpose |
|------------|---------|
| C17 | Core implementation |
| POSIX Sockets | Network communication |
| UDP | Transport protocol |
| GTPv1-U | Tunneling protocol |
| IPv4 | Inner network packet |
| Python 3 | Integration testing |
| GCC | Compilation |
| GNU Make | Build automation |
| GitHub Actions | Continuous integration |
| ASan / UBSan | Runtime error detection |

## Project Structure

```text
gtpu-tunnel-simulator/
├── .github/
│   └── workflows/
│       └── test.yml
├── include/
│   ├── gtpu.h
│   └── lab.h
├── src/
│   ├── gnodeb.c
│   ├── upf.c
│   ├── gtpu.c
│   ├── network.c
│   ├── tunnel.c
│   └── logger.c
├── tests/
│   ├── unit.c
│   └── integration.py
├── .gitignore
├── Makefile
└── README.md
```

## Requirements

- Linux or WSL Ubuntu
- GCC with C17 support
- GNU Make
- Python 3

Install the required dependencies:

```bash
sudo apt update
sudo apt install build-essential python3
```

## Build

Build the project using:

```bash
make
```

The executable files will be generated in the `build/` directory:

```text
build/
├── gnodeb
└── upf
```

## Usage

### Start the UPF Server

Open the first terminal:

```bash
./build/upf
```

The UPF listens on:

```text
127.0.0.1:2152
```

### Start the gNodeB Client

Open a second terminal and send an Echo Request:

```bash
./build/gnodeb echo
```

Send a G-PDU through an existing tunnel:

```bash
./build/gnodeb send 1001 "Hello"
./build/gnodeb send 1002 "LTE"
./build/gnodeb send 1001 "5G"
```

Test an unknown TEID:

```bash
./build/gnodeb send 9999 "unknown"
```

### Example UPF Output

```text
READY 127.0.0.1:2152 TEIDs=1001,1002

Echo Response seq=4660

G-PDU TEID=1001 packets=1 bytes=33 text=Hello
G-PDU TEID=1002 packets=1 bytes=31 text=LTE
G-PDU TEID=1001 packets=2 bytes=63 text=5G

DROP unknown TEID=9999
```

Timestamps are omitted for readability. Echo sequence numbers vary between runs.

## Packet Architecture

```text
+------------+-----------+------------+------------+-----------+---------+
| Outer IPv4 | Outer UDP | GTP-U      | Inner IPv4 | Inner UDP | Payload |
+------------+-----------+------------+------------+-----------+---------+
```

The application constructs the GTP-U message and its inner IPv4/UDP packet. The operating system handles the outer IPv4 and UDP headers.

The basic GTP-U header contains:

| Field | Size |
|-------|------|
| Flags | 1 byte |
| Message Type | 1 byte |
| Length | 2 bytes |
| TEID | 4 bytes |

The maximum supported text payload is 1464 bytes.

## Testing

Run all unit and integration tests:

```bash
make test
```

Expected result:

```text
Unit tests PASS
Integration PASS
```

The tests cover:

- GTP-U packet serialization
- GTP-U packet parsing
- Echo Request and Response validation
- Invalid packet rejection
- IPv4 checksum validation
- TEID lookup
- Per-tunnel traffic accounting
- End-to-end UDP communication

## Memory and Runtime Analysis

Run AddressSanitizer and UndefinedBehaviorSanitizer:

```bash
make sanitize
```

Run Valgrind on the unit tests:

```bash
sudo apt install valgrind
make valgrind
```

## Continuous Integration

The project uses GitHub Actions to automate build and test execution.

The CI workflow is defined in:

```text
.github/workflows/test.yml
```

Local unit tests, integration tests, sanitizer tests, and the GitHub Actions workflow have passed successfully.

## Makefile Commands

| Command | Description |
|---------|-------------|
| `make` | Build the project |
| `make test` | Run all tests |
| `make demo` | Run the integration demonstration |
| `make sanitize` | Run ASan and UBSan tests |
| `make valgrind` | Run memory analysis on unit tests |
| `make clean` | Remove build artifacts |

## Technical Skills Demonstrated

- Low-level C programming
- Telecom protocol implementation
- Linux network programming
- Binary packet serialization and deserialization
- Bitwise operations
- Pointer and buffer management
- Network Byte Order
- Protocol validation
- Automated software testing
- Debugging and runtime error detection
- Git and CI workflows

## Limitations

This project is an educational implementation of a limited subset of GTPv1-U.

It does not currently implement:

- Dynamic tunnel establishment
- GTP-U extension headers
- QoS Flow Identifier (QFI)
- PFCP control-plane integration
- Real IP traffic forwarding
- Full 5G N3 interface functionality

It is not intended to replace a production-ready UPF or a complete GTP-U protocol stack.

## Future Improvements

- Dynamic tunnel management
- GTP-U extension header support
- QFI support
- Packet capture and Wireshark analysis
- PFCP integration
- Performance optimization

## Reference

- [3GPP TS 29.281 - GTPv1-U Specification](https://www.etsi.org/deliver/etsi_ts/129200_129299/129281/18.01.00_60/ts_129281v180100p.pdf)
