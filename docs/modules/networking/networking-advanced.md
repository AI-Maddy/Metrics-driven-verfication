---
title: Advanced Networking
icon: material/network
tags: [Networking]
---

# :satellite: Advanced Networking

| Module | Key Test Obligations |
|--------|---------------------|
| `ZeroCopyPacket` | Zero-copy reference counted, data integrity, no heap alloc per packet |
| `NICRxRing` | Ring wrap-around, DMA descriptor, full ring drops gracefully |
| `RDMAMemory` | RDMA region register/deregister, no local copy, ordering preserved |
| `PacketScheduler` | Priority scheduling, strict priority, weighted fair queue |
