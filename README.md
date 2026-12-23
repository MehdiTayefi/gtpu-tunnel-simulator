# GTP-U tunnel simulator

A C17 loopback lab for a small subset of 3GPP TS 29.281. Two processes exchange UDP datagrams over 127.0.0.1. No root privileges, radio equipment or external network needed for the demo.

## Run on Ubuntu or WSL Ubuntu

    sudo apt update
    sudo apt install build-essential python3
    make test

The test starts and stops its own receiver on a temporary port. Look for "Unit tests PASS" and "Integration PASS". Use "make demo" to repeat just the two-process demo.

For manual use, run each terminal from the project root.

Terminal A

    ./build/upf | tee upf.log

Terminal B

    ./build/gnodeb echo
    ./build/gnodeb send 1001 "Hello"
    ./build/gnodeb send 1002 "LTE"
    ./build/gnodeb send 1001 "5G"
    ./build/gnodeb send 9999 "unknown"

Stop A with Ctrl+C. If port 2152 is occupied, run "export GTP_PORT=32152" in both shells before launching either program. Echo waits up to two seconds. Data has no acknowledgement. Verify receipt in A. The displayed byte count includes the inner IPv4 and UDP headers. Counters reset on restart. Use ASCII for readable logs. Nonprintable bytes display as dots. Maximum text length is 1464 bytes.

## Design

    gnodeb -> [GTP-U | IPv4 | UDP | text] via loopback UDP -> upf
    gnodeb <- Echo Response matching the request sequence <- upf

- src/gtpu.c serializes fields explicitly in network byte order. The decoder returns a borrowed view into the input buffer. It remains valid until that buffer is reused.
- src/network.c creates the local endpoints. src/logger.c timestamps events on stdout.
- src/tunnel.c looks up the static receiver TEIDs. src/upf.c updates per-tunnel counts only after validating the inner packet.
- tests/unit.c checks byte vectors, bounds, invalid headers, IP checksum and tunnel lookup. tests/integration.py uses the Python standard library to exercise the compiled programs and compare a response with an independent byte vector.

## Protocol scope

[3GPP TS 29.281 V18.1.0](https://www.etsi.org/deliver/etsi_ts/129200_129299/129281/18.01.00_60/ts_129281v180100p.pdf), clauses 4, 5, 7 and 8.

The lab accepts basic G-PDUs (flags 0x30, message type 255) with a nonzero TEID and a fixed IPv4/UDP profile. No IP options, fragments or UDP checksum. Echo uses flags 0x32, zero TEID, a sequence number and a Recovery IE in the response. Unsupported variants are dropped. No extension headers, QFI, dynamic tunnel setup, real traffic forwarding, complete N3 stack or production interoperability claims.

## Diagnostics

- make clean removes compiled output. make rebuilds the applications.
- make sanitize rebuilds and tests with GCC AddressSanitizer and UndefinedBehaviorSanitizer, then cleans on success. Run make again before manual use.
- sudo apt install valgrind, then make clean and make valgrind for the unit binary.
- Optional local capture during manual use with tcpdump installed, before sending messages

      sudo tcpdump -i lo -s 0 -w demo.pcap 'udp port 2152'

  Stop with Ctrl+C and open demo.pcap in Wireshark. Filter with udp.port == 2152 and expand GTP, then the inner IP and UDP layers.
