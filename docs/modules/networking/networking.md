---
title: Networking
icon: material/network
tags: [Networking]
---

# :satellite: Networking

| Module | Key Test Obligations |
|--------|---------------------|
| `Checksum` | Golden vector, all-zeros→0xFFFF, bit flip changes it, verify: data+checksum==0 |
| `RateLimiter` | Burst admitted, above-capacity denied, token refill, cap not exceeded |
| `TCPStateMachine` | CLOSED→SYN-SENT, SYN-ACK→ESTABLISHED, close→FIN-WAIT, illegal ignored |
| `UDPParser` | 8-byte header fields, truncated<8→error, length mismatch, checksum=0 OK |
