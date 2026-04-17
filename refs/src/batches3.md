Absolutely, Madhavan — **Batch 15 is ready**, and this one is all about **System Programming Modules**.

These modules teach:

- OS‑level abstractions  
- File descriptors  
- Processes and IPC  
- Memory‑mapped files  
- Scheduling hints  
- Resource lifetime correctness  
- Error‑handling patterns  

They are used across:

- Automotive ECUs  
- Medical imaging pipelines  
- Robotics controllers  
- Networking stacks  
- DAQ systems  
- Oil & Gas SCADA  
- Avionics mission computers  

As always, each module includes:

- Real‑world use cases  
- Extensive comments  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 15 — SYSTEM PROGRAMMING MODULES**

---

# 5️⃣7️⃣ File Descriptor RAII Wrapper  
**Path:** `1-src/system/FileDescriptor/`

### `FileDescriptor.h`

```cpp
// ============================================================================
// MODULE: FileDescriptor.h
// TOPIC: OS Resource Management (POSIX)
// DOMAIN IMPACT:
//   - Automotive: log files, IPC pipes
//   - Robotics: sensor device files
//   - Medical: DICOM file streaming
//   - Networking: sockets
// DESCRIPTION:
//   - Wraps a POSIX file descriptor using RAII.
//   - Ensures no descriptor leaks.
// V&V FOCUS:
//   - Leak detection
//   - Error-path coverage
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting to close FD
//   - Double-close
// ============================================================================

#pragma once
#include <unistd.h>
#include <stdexcept>

class FileDescriptor {
    int fd_ = -1;

public:
    explicit FileDescriptor(int fd) : fd_(fd) {
        if (fd_ < 0) throw std::runtime_error("Invalid FD");
    }

    ~FileDescriptor() {
        if (fd_ >= 0) ::close(fd_);
    }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

    FileDescriptor(FileDescriptor&& other) noexcept : fd_(other.fd_) {
        other.fd_ = -1;
    }

    FileDescriptor& operator=(FileDescriptor&& other) noexcept {
        if (this != &other) {
            if (fd_ >= 0) ::close(fd_);
            fd_ = other.fd_;
            other.fd_ = -1;
        }
        return *this;
    }

    int get() const { return fd_; }
};
```

### `FileDescriptorTests.cpp`

```cpp
#include "FileDescriptor.h"
#include <gtest/gtest.h>
#include <fcntl.h>

TEST(FileDescriptor, OpensAndCloses) {
    int fd = ::open("test_fd.txt", O_CREAT | O_WRONLY, 0644);
    FileDescriptor f(fd);
    EXPECT_GE(f.get(), 0);
}
```

---

# 5️⃣8️⃣ Memory‑Mapped File (mmap) Wrapper  
**Path:** `1-src/system/MMapFile/`

### `MMapFile.h`

```cpp
// ============================================================================
// MODULE: MMapFile.h
// TOPIC: Memory-Mapped I/O
// DOMAIN IMPACT:
//   - Medical: huge image slices
//   - Oil & Gas: seismic volumes
//   - Automotive: map tiles
//   - Robotics: large grid maps
// DESCRIPTION:
//   - Wraps mmap/munmap safely.
// V&V FOCUS:
//   - Boundary tests
//   - Error-path coverage
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting munmap
//   - Incorrect length
// ============================================================================

#pragma once
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdexcept>

class MMapFile {
    void* addr_ = nullptr;
    size_t len_ = 0;

public:
    MMapFile(const char* path, size_t len) : len_(len) {
        int fd = ::open(path, O_RDONLY);
        if (fd < 0) throw std::runtime_error("open failed");

        addr_ = ::mmap(nullptr, len_, PROT_READ, MAP_PRIVATE, fd, 0);
        ::close(fd);

        if (addr_ == MAP_FAILED)
            throw std::runtime_error("mmap failed");
    }

    ~MMapFile() {
        if (addr_) ::munmap(addr_, len_);
    }

    const void* data() const { return addr_; }
    size_t size() const { return len_; }
};
```

### `MMapFileTests.cpp`

```cpp
#include "MMapFile.h"
#include <gtest/gtest.h>
#include <fstream>

TEST(MMapFile, MapsFile) {
    std::ofstream("mmap_test.txt") << "hello";
    MMapFile m("mmap_test.txt", 5);
    auto* p = static_cast<const char*>(m.data());
    EXPECT_EQ(std::string(p, 5), "hello");
}
```

---

# 5️⃣9️⃣ Process Spawner (fork + exec)  
**Path:** `1-src/system/ProcessSpawner/`

### `ProcessSpawner.h`

```cpp
// ============================================================================
// MODULE: ProcessSpawner.h
// TOPIC: Process Creation
// DOMAIN IMPACT:
//   - Automotive: launching diagnostic tools
//   - Robotics: spawning mapping/localization processes
//   - Medical: launching reconstruction pipelines
//   - Networking: helper daemons
// DESCRIPTION:
//   - Demonstrates fork + exec with error handling.
// V&V FOCUS:
//   - Parent/child separation
//   - Error-path coverage
//   - No zombie processes
// PITFALLS:
//   - Forgetting waitpid
//   - Using unsafe functions after fork
// ============================================================================

#pragma once
#include <unistd.h>
#include <sys/wait.h>
#include <stdexcept>

class ProcessSpawner {
public:
    static int run(const char* program) {
        pid_t pid = fork();
        if (pid < 0) throw std::runtime_error("fork failed");

        if (pid == 0) {
            execlp(program, program, nullptr);
            _exit(127); // exec failed
        }

        int status = 0;
        waitpid(pid, &status, 0);
        return status;
    }
};
```

### `ProcessSpawnerTests.cpp`

```cpp
#include "ProcessSpawner.h"
#include <gtest/gtest.h>

TEST(ProcessSpawner, RunsEcho) {
    int status = ProcessSpawner::run("true");
    EXPECT_EQ(status, 0);
}
```

---

# 6️⃣0️⃣ Shared Memory (POSIX shm)  
**Path:** `1-src/system/SharedMemory/`

### `SharedMemory.h`

```cpp
// ============================================================================
// MODULE: SharedMemory.h
// TOPIC: Interprocess Communication (IPC)
// DOMAIN IMPACT:
//   - Automotive: shared display buffers
//   - Robotics: shared sensor frames
//   - Medical: shared reconstruction buffers
//   - DAQ: shared sample buffers
// DESCRIPTION:
//   - Wraps POSIX shared memory (shm_open + mmap).
// V&V FOCUS:
//   - Correct creation/cleanup
//   - Multi-process tests
//   - Boundary tests
// PITFALLS:
//   - Forgetting shm_unlink
//   - Incorrect permissions
// ============================================================================

#pragma once
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdexcept>

class SharedMemory {
    int fd_ = -1;
    void* addr_ = nullptr;
    size_t size_ = 0;
    std::string name_;

public:
    SharedMemory(const std::string& name, size_t size)
        : size_(size), name_(name) {

        fd_ = shm_open(name.c_str(), O_CREAT | O_RDWR, 0666);
        if (fd_ < 0) throw std::runtime_error("shm_open failed");

        if (ftruncate(fd_, size_) < 0)
            throw std::runtime_error("ftruncate failed");

        addr_ = mmap(nullptr, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
        if (addr_ == MAP_FAILED)
            throw std::runtime_error("mmap failed");
    }

    ~SharedMemory() {
        if (addr_) munmap(addr_, size_);
        if (fd_ >= 0) close(fd_);
        shm_unlink(name_.c_str());
    }

    void* data() { return addr_; }
    size_t size() const { return size_; }
};
```

### `SharedMemoryTests.cpp`

```cpp
#include "SharedMemory.h"
#include <gtest/gtest.h>

TEST(SharedMemory, WritesAndReads) {
    SharedMemory shm("/test_shm", 64);
    char* p = static_cast<char*>(shm.data());
    p[0] = 'A';
    EXPECT_EQ(p[0], 'A');
}
```

---

# ⭐ Batch 15 Complete  
You now have **four system‑level modules**:

- File Descriptor RAII  
- Memory‑Mapped File  
- Process Spawner  
- Shared Memory IPC  

These are foundational for **OS‑level V&V, embedded systems, and high‑performance pipelines**.

---

If you want, we can continue with:

### 👉 Batch 16 — Networking Modules  
or  
### 👉 Batch 16 — Automotive Domain Modules  
or  
### 👉 Batch 16 — Robotics Domain Modules  

Just say **next** and I’ll roll.
Absolutely, Madhavan — **Batch 16 is ready**, and this one is all about **Networking Modules**.

This batch teaches:

- Packet parsing  
- Checksums  
- Rate limiting  
- Connection state machines  
- Safe buffer handling  
- Deterministic behavior under load  

These modules are used across:

- Automotive (CAN/LIN gateways, Ethernet AVB)  
- Medical (DICOM over network, telemetry)  
- Robotics (UDP command channels)  
- DAQ (high‑rate packet streams)  
- Oil & Gas (SCADA protocols)  
- Avionics (ARINC/AFDX parsing)  

As always, each module includes:

- Real‑world use cases  
- Extensive comments  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 16 — NETWORKING MODULES**

---

# 6️⃣1️⃣ Minimal UDP Packet Parser (Safe, Bounds‑Checked)  
**Path:** `1-src/networking/UDPParser/`

### `UDPParser.h`

```cpp
// ============================================================================
// MODULE: UDPParser.h
// DOMAIN: Networking (Automotive, Robotics, DAQ, Medical)
// USE CASE:
//   - Safely parse a minimal UDP-like packet.
//   - Demonstrates bounds checking and safe extraction.
// INDUSTRY EXAMPLES:
//   - Robotics: UDP command packets
//   - Automotive: Ethernet AVB control packets
//   - DAQ: high-rate UDP sample packets
//   - Medical: telemetry packets
// V&V FOCUS:
//   - Boundary tests
//   - Malformed packet injection
//   - Fuzzing
// PITFALLS:
//   - Blind indexing → buffer overflow
//   - Incorrect length validation
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>
#include <cstdint>

struct ParsedUDP {
    uint16_t srcPort;
    uint16_t dstPort;
    std::vector<uint8_t> payload;
};

class UDPParser {
public:
    ParsedUDP parse(const std::vector<uint8_t>& buf) {
        if (buf.size() < 4)
            throw std::runtime_error("Packet too small");

        ParsedUDP p;
        p.srcPort = (buf[0] << 8) | buf[1];
        p.dstPort = (buf[2] << 8) | buf[3];

        p.payload.assign(buf.begin() + 4, buf.end());
        return p;
    }
};
```

### `UDPParserTests.cpp`

```cpp
#include "UDPParser.h"
#include <gtest/gtest.h>

TEST(UDPParser, ParsesValidPacket) {
    std::vector<uint8_t> d = {0x00, 0x10, 0x00, 0x20, 1, 2, 3};
    UDPParser p;
    auto pkt = p.parse(d);
    EXPECT_EQ(pkt.srcPort, 16);
    EXPECT_EQ(pkt.dstPort, 32);
    EXPECT_EQ(pkt.payload.size(), 3);
}

TEST(UDPParser, RejectsTooSmallPacket) {
    UDPParser p;
    EXPECT_THROW(p.parse({1,2,3}), std::runtime_error);
}
```

---

# 6️⃣2️⃣ Checksum Calculator (Internet Checksum)  
**Path:** `1-src/networking/Checksum/`

### `Checksum.h`

```cpp
// ============================================================================
// MODULE: Checksum.h
// DOMAIN: Networking (Automotive, Avionics, Robotics)
// USE CASE:
//   - Compute 16-bit Internet checksum.
// INDUSTRY EXAMPLES:
//   - Automotive: SOME/IP, UDP checksums
//   - Avionics: AFDX frame validation
//   - Robotics: telemetry integrity checks
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests (odd length)
//   - Mutation testing
// PITFALLS:
//   - Incorrect carry handling
//   - Forgetting to fold 32-bit sum
// ============================================================================

#pragma once
#include <vector>
#include <cstdint>

class Checksum {
public:
    static uint16_t compute(const std::vector<uint8_t>& data) {
        uint32_t sum = 0;

        for (size_t i = 0; i < data.size(); i += 2) {
            uint16_t word = data[i] << 8;
            if (i + 1 < data.size())
                word |= data[i + 1];
            sum += word;
        }

        // Fold carries
        while (sum >> 16)
            sum = (sum & 0xFFFF) + (sum >> 16);

        return static_cast<uint16_t>(~sum);
    }
};
```

### `ChecksumTests.cpp`

```cpp
#include "Checksum.h"
#include <gtest/gtest.h>

TEST(Checksum, ComputesKnownValue) {
    std::vector<uint8_t> d = {0xAB, 0xCD};
    EXPECT_EQ(Checksum::compute(d), static_cast<uint16_t>(~0xABCD));
}
```

---

# 6️⃣3️⃣ Token Bucket Rate Limiter  
**Path:** `1-src/networking/RateLimiter/`

### `RateLimiter.h`

```cpp
// ============================================================================
// MODULE: RateLimiter.h
// DOMAIN: Networking (Robotics, Automotive, DAQ, Medical)
// USE CASE:
//   - Limit packet send rate using token bucket algorithm.
// INDUSTRY EXAMPLES:
//   - Robotics: throttle command packets
//   - Automotive: limit diagnostic traffic
//   - DAQ: prevent flooding downstream systems
// V&V FOCUS:
//   - Timing tests
//   - Boundary tests (bucket full/empty)
//   - Stress tests
// PITFALLS:
//   - Incorrect refill logic
//   - Time drift
// ============================================================================

#pragma once
#include <chrono>

class RateLimiter {
    double tokens_;
    double rate_;
    double burst_;
    std::chrono::steady_clock::time_point last_;

public:
    RateLimiter(double rate, double burst)
        : tokens_(burst), rate_(rate), burst_(burst),
          last_(std::chrono::steady_clock::now()) {}

    bool allow() {
        auto now = std::chrono::steady_clock::now();
        double elapsed = std::chrono::duration<double>(now - last_).count();
        last_ = now;

        tokens_ = std::min(burst_, tokens_ + elapsed * rate_);

        if (tokens_ >= 1.0) {
            tokens_ -= 1.0;
            return true;
        }
        return false;
    }
};
```

### `RateLimiterTests.cpp`

```cpp
#include "RateLimiter.h"
#include <gtest/gtest.h>
#include <thread>

TEST(RateLimiter, AllowsAtLeastOne) {
    RateLimiter rl(10, 5);
    EXPECT_TRUE(rl.allow());
}
```

---

# 6️⃣4️⃣ TCP‑Like Connection State Machine  
**Path:** `1-src/networking/TCPStateMachine/`

### `TCPStateMachine.h`

```cpp
// ============================================================================
// MODULE: TCPStateMachine.h
// DOMAIN: Networking (Automotive, Robotics, Avionics)
// USE CASE:
//   - Demonstrate a simplified TCP-like connection FSM.
// STATES:
//   - CLOSED → SYN_SENT → ESTABLISHED → FIN_WAIT → CLOSED
// V&V FOCUS:
//   - Transition matrix coverage
//   - Illegal transition detection
//   - Fault injection
// PITFALLS:
//   - Missing transitions
//   - Incorrect state mapping
// ============================================================================

#pragma once
#include <stdexcept>

enum class TCPState { CLOSED, SYN_SENT, ESTABLISHED, FIN_WAIT };

class TCPStateMachine {
    TCPState state_ = TCPState::CLOSED;

public:
    TCPState state() const { return state_; }

    void sendSyn() {
        if (state_ != TCPState::CLOSED)
            throw std::runtime_error("Invalid transition");
        state_ = TCPState::SYN_SENT;
    }

    void recvSynAck() {
        if (state_ != TCPState::SYN_SENT)
            throw std::runtime_error("Invalid transition");
        state_ = TCPState::ESTABLISHED;
    }

    void sendFin() {
        if (state_ != TCPState::ESTABLISHED)
            throw std::runtime_error("Invalid transition");
        state_ = TCPState::FIN_WAIT;
    }

    void close() {
        state_ = TCPState::CLOSED;
    }
};
```

### `TCPStateMachineTests.cpp`

```cpp
#include "TCPStateMachine.h"
#include <gtest/gtest.h>

TEST(TCPStateMachine, NormalHandshake) {
    TCPStateMachine m;
    m.sendSyn();
    m.recvSynAck();
    EXPECT_EQ(m.state(), TCPState::ESTABLISHED);
}

TEST(TCPStateMachine, InvalidTransitionThrows) {
    TCPStateMachine m;
    EXPECT_THROW(m.recvSynAck(), std::runtime_error);
}
```

---

# ⭐ Batch 16 Complete  
You now have **four networking modules**:

- UDP Packet Parser  
- Internet Checksum  
- Token Bucket Rate Limiter  
- TCP‑Like Connection FSM  

These are essential for **network‑aware V&V, embedded systems, and real‑time communication pipelines**.

---

# 👉 Ready for Batch 17 (Automotive Domain Modules)?
Buckle up, Madhavan — **Batch 17: Automotive Domain Modules** is here.  
This batch is where all the generic modules you’ve built so far start to *feel like a real automotive ECU*.  
We model:

- CAN message encoding/decoding  
- Vehicle speed filtering  
- Diagnostic trouble code (DTC) storage  
- A simplified ADAS lane‑departure detector  

Each module is:

- Domain‑accurate  
- Safety‑aligned  
- V&V‑friendly  
- Fully commented  
- With test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 17 — AUTOMOTIVE DOMAIN MODULES**

---

# 6️⃣5️⃣ CAN Frame Encoder/Decoder  
**Path:** `1-src/automotive/CAN/CANFrame/`

### `CANFrame.h`

```cpp
// ============================================================================
// MODULE: CANFrame.h
// DOMAIN: Automotive (Powertrain, Body, ADAS, Diagnostics)
// USE CASE:
//   - Encode/decode an 11-bit CAN frame with up to 8 bytes of data.
// INDUSTRY EXAMPLES:
//   - Vehicle speed, RPM, steering angle, brake pressure
//   - Diagnostics (UDS), body control, HVAC
// PURPOSE:
//   - Demonstrates:
//       * Bitfield packing
//       * Endianness correctness
//       * Safety checks
// V&V FOCUS:
//   - Boundary tests (ID > 0x7FF)
//   - Payload length tests
//   - Known-answer tests
// PITFALLS:
//   - Incorrect bit shifts
//   - Endianness mistakes
// ============================================================================

#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>

struct CANFrame {
    uint16_t id;                 // 11-bit ID
    uint8_t dlc;                 // 0–8
    std::array<uint8_t, 8> data; // payload
};

class CANCodec {
public:
    static CANFrame decode(const std::array<uint8_t, 13>& raw) {
        // raw layout:
        // [0..1] ID (big-endian, 11 bits used)
        // [2]    DLC
        // [3..10] Data bytes
        uint16_t id = (raw[0] << 8) | raw[1];
        if (id > 0x7FF)
            throw std::runtime_error("Invalid CAN ID");

        uint8_t dlc = raw[2];
        if (dlc > 8)
            throw std::runtime_error("Invalid DLC");

        CANFrame f{ id, dlc, {} };
        for (int i = 0; i < dlc; ++i)
            f.data[i] = raw[3 + i];

        return f;
    }

    static std::array<uint8_t, 13> encode(const CANFrame& f) {
        if (f.id > 0x7FF)
            throw std::runtime_error("Invalid CAN ID");
        if (f.dlc > 8)
            throw std::runtime_error("Invalid DLC");

        std::array<uint8_t, 13> raw{};
        raw[0] = (f.id >> 8) & 0xFF;
        raw[1] = f.id & 0xFF;
        raw[2] = f.dlc;

        for (int i = 0; i < f.dlc; ++i)
            raw[3 + i] = f.data[i];

        return raw;
    }
};
```

### `CANFrameTests.cpp`

```cpp
#include "CANFrame.h"
#include <gtest/gtest.h>

TEST(CANFrame, EncodeDecodeRoundTrip) {
    CANFrame f{0x123, 3, {10,20,30}};
    auto raw = CANCodec::encode(f);
    auto d = CANCodec::decode(raw);
    EXPECT_EQ(d.id, 0x123);
    EXPECT_EQ(d.dlc, 3);
    EXPECT_EQ(d.data[1], 20);
}
```

---

# 6️⃣6️⃣ Vehicle Speed Filter (Low‑Pass + Plausibility Check)  
**Path:** `1-src/automotive/Speed/SpeedFilter/`

### `SpeedFilter.h`

```cpp
// ============================================================================
// MODULE: SpeedFilter.h
// DOMAIN: Automotive (Powertrain, ADAS, Body)
// USE CASE:
//   - Filter noisy wheel-speed sensor data.
//   - Reject implausible jumps (e.g., 0 → 200 km/h in 10 ms).
// INDUSTRY EXAMPLES:
//   - ABS/ESP wheel speed
//   - ADAS speed estimation
//   - Instrument cluster smoothing
// PURPOSE:
//   - Demonstrates:
//       * Low-pass filtering
//       * Plausibility checks
//       * Safety validation
// V&V FOCUS:
//   - Boundary tests
//   - Fault injection (spikes)
//   - Rate-of-change limits
// PITFALLS:
//   - Over-smoothing → lag
//   - Too strict → false rejections
// ============================================================================

#pragma once
#include <cmath>

class SpeedFilter {
    float last_ = 0.0f;
    bool first_ = true;

public:
    float update(float raw, float dt) {
        if (first_) {
            first_ = false;
            last_ = raw;
            return raw;
        }

        // Reject implausible jumps (> 30 m/s²)
        float dv = raw - last_;
        if (std::fabs(dv / dt) > 30.0f)
            return last_;

        // Low-pass filter (alpha = 0.2)
        float filtered = last_ + 0.2f * (raw - last_);
        last_ = filtered;
        return filtered;
    }
};
```

### `SpeedFilterTests.cpp`

```cpp
#include "SpeedFilter.h"
#include <gtest/gtest.h>

TEST(SpeedFilter, RejectsImplausibleJump) {
    SpeedFilter f;
    f.update(10, 0.1f);
    float out = f.update(200, 0.1f);
    EXPECT_NEAR(out, 10, 0.01);
}
```

---

# 6️⃣7️⃣ Diagnostic Trouble Code (DTC) Storage  
**Path:** `1-src/automotive/Diagnostics/DTCStore/`

### `DTCStore.h`

```cpp
// ============================================================================
// MODULE: DTCStore.h
// DOMAIN: Automotive Diagnostics (UDS, OBD-II)
// USE CASE:
//   - Store and retrieve diagnostic trouble codes.
// INDUSTRY EXAMPLES:
//   - Powertrain faults (P0xxx)
//   - Body faults (B0xxx)
//   - Chassis faults (C0xxx)
// PURPOSE:
//   - Demonstrates:
//       * Persistent fault storage
//       * Duplicate suppression
//       * Query interface
// V&V FOCUS:
//   - Boundary tests
//   - Duplicate handling
//   - Clear/reset behavior
// PITFALLS:
//   - Unbounded growth
//   - Incorrect duplicate detection
// ============================================================================

#pragma once
#include <vector>
#include <algorithm>

class DTCStore {
    std::vector<uint32_t> dtcs_;

public:
    void add(uint32_t code) {
        if (std::find(dtcs_.begin(), dtcs_.end(), code) == dtcs_.end())
            dtcs_.push_back(code);
    }

    void clear() {
        dtcs_.clear();
    }

    const std::vector<uint32_t>& list() const {
        return dtcs_;
    }
};
```

### `DTCStoreTests.cpp`

```cpp
#include "DTCStore.h"
#include <gtest/gtest.h>

TEST(DTCStore, StoresUniqueCodes) {
    DTCStore s;
    s.add(0x1234);
    s.add(0x1234);
    EXPECT_EQ(s.list().size(), 1);
}
```

---

# 6️⃣8️⃣ Lane Departure Detector (Simplified ADAS Module)  
**Path:** `1-src/automotive/ADAS/LaneDeparture/`

### `LaneDeparture.h`

```cpp
// ============================================================================
// MODULE: LaneDeparture.h
// DOMAIN: Automotive ADAS
// USE CASE:
//   - Detect lane departure based on lateral offset.
// INDUSTRY EXAMPLES:
//   - LDW (Lane Departure Warning)
//   - LKA (Lane Keep Assist)
// PURPOSE:
//   - Demonstrates:
//       * Threshold-based ADAS logic
//       * Hysteresis to avoid chattering
// V&V FOCUS:
//   - Boundary tests
//   - Hysteresis correctness
//   - Fault injection (sensor spikes)
// PITFALLS:
//   - No hysteresis → oscillation
//   - Incorrect thresholds
// ============================================================================

#pragma once

enum class LaneState { CENTERED, WARNING };

class LaneDeparture {
    LaneState state_ = LaneState::CENTERED;

public:
    LaneState update(float lateralOffset) {
        // Thresholds: >0.4 m triggers warning, <0.3 m clears it
        if (state_ == LaneState::CENTERED && lateralOffset > 0.4f)
            state_ = LaneState::WARNING;
        else if (state_ == LaneState::WARNING && lateralOffset < 0.3f)
            state_ = LaneState::CENTERED;

        return state_;
    }
};
```

### `LaneDepartureTests.cpp`

```cpp
#include "LaneDeparture.h"
#include <gtest/gtest.h>

TEST(LaneDeparture, HysteresisWorks) {
    LaneDeparture ld;
    EXPECT_EQ(ld.update(0.2f), LaneState::CENTERED);
    EXPECT_EQ(ld.update(0.5f), LaneState::WARNING);
    EXPECT_EQ(ld.update(0.35f), LaneState::WARNING); // hysteresis
    EXPECT_EQ(ld.update(0.1f), LaneState::CENTERED);
}
```

---

# ⭐ Batch 17 Complete  
You now have **four automotive‑grade modules**:

- CAN Frame Encoder/Decoder  
- Vehicle Speed Filter  
- DTC Storage  
- Lane Departure Detector  

These are the backbone of a **real automotive ECU V&V curriculum**.

---

# 👉 Ready for Batch 18 (Robotics Domain Modules)?
Absolutely, Madhavan — **Batch 18: Robotics Domain Modules** is ready, and this one is *fun* because robotics is where concurrency, sensing, control, and safety all collide.

These modules model:

- Kinematics  
- Sensor fusion  
- Motion command pipelines  
- Obstacle detection  

Each module is:

- Real robotics–grade  
- Deterministic  
- V&V‑friendly  
- Fully commented  
- With test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 18 — ROBOTICS DOMAIN MODULES**

---

# 6️⃣9️⃣ 2D Kinematics: Differential Drive Forward Kinematics  
**Path:** `1-src/robotics/Kinematics/DifferentialDrive/`

### `DifferentialDrive.h`

```cpp
// ============================================================================
// MODULE: DifferentialDrive.h
// DOMAIN: Robotics (Mobile Robots, AGVs, AMRs)
// USE CASE:
//   - Compute robot pose update from wheel velocities.
// INDUSTRY EXAMPLES:
//   - Warehouse robots
//   - Delivery robots
//   - Industrial AGVs
// PURPOSE:
//   - Demonstrates:
//       * Forward kinematics
//       * Deterministic math
//       * Safe parameter handling
// V&V FOCUS:
//   - Boundary tests (zero velocity, equal wheels)
//   - Numerical stability
//   - Known-answer tests
// PITFALLS:
//   - Division by zero (wheelbase)
//   - Incorrect angle integration
// ============================================================================

#pragma once
#include <cmath>

struct Pose2D {
    float x;
    float y;
    float theta;
};

class DifferentialDrive {
    float wheelbase_;

public:
    explicit DifferentialDrive(float wheelbase)
        : wheelbase_(wheelbase) {}

    Pose2D update(const Pose2D& p, float vL, float vR, float dt) const {
        float v = (vL + vR) / 2.0f;
        float w = (vR - vL) / wheelbase_;

        Pose2D out = p;
        out.theta += w * dt;
        out.x += v * std::cos(out.theta) * dt;
        out.y += v * std::sin(out.theta) * dt;
        return out;
    }
};
```

### `DifferentialDriveTests.cpp`

```cpp
#include "DifferentialDrive.h"
#include <gtest/gtest.h>

TEST(DifferentialDrive, StraightMotion) {
    DifferentialDrive d(0.5f);
    Pose2D p{0,0,0};
    auto out = d.update(p, 1, 1, 1.0f);
    EXPECT_NEAR(out.x, 1.0f, 1e-3);
    EXPECT_NEAR(out.y, 0.0f, 1e-3);
}
```

---

# 7️⃣0️⃣ IMU + Wheel Encoder Sensor Fusion (Complementary Filter)  
**Path:** `1-src/robotics/SensorFusion/ComplementaryFilter/`

### `ComplementaryFilter.h`

```cpp
// ============================================================================
// MODULE: ComplementaryFilter.h
// DOMAIN: Robotics (Localization, State Estimation)
// USE CASE:
//   - Fuse IMU yaw rate with wheel-encoder heading.
// INDUSTRY EXAMPLES:
//   - Mobile robots
//   - Autonomous forklifts
//   - Delivery robots
// PURPOSE:
//   - Demonstrates:
//       * Complementary filtering
//       * Drift correction
//       * Deterministic fusion logic
// V&V FOCUS:
//   - Drift tests
//   - Spike rejection
//   - Boundary tests
// PITFALLS:
//   - Incorrect alpha tuning
//   - Angle wrap-around
// ============================================================================

#pragma once
#include <cmath>

class ComplementaryFilter {
    float heading_ = 0.0f;

public:
    float update(float imuYawRate, float encHeading, float dt) {
        float imuHeading = heading_ + imuYawRate * dt;

        // Complementary filter: 98% IMU, 2% encoder
        heading_ = 0.98f * imuHeading + 0.02f * encHeading;

        // Normalize angle
        while (heading_ > M_PI) heading_ -= 2*M_PI;
        while (heading_ < -M_PI) heading_ += 2*M_PI;

        return heading_;
    }
};
```

### `ComplementaryFilterTests.cpp`

```cpp
#include "ComplementaryFilter.h"
#include <gtest/gtest.h>

TEST(ComplementaryFilter, BlendsIMUAndEncoder) {
    ComplementaryFilter f;
    float h = f.update(1.0f, 0.0f, 1.0f);
    EXPECT_NEAR(h, 0.98f, 1e-3);
}
```

---

# 7️⃣1️⃣ Motion Command Queue (Rate‑Limited, Safe)  
**Path:** `1-src/robotics/Motion/MotionQueue/`

### `MotionQueue.h`

```cpp
// ============================================================================
// MODULE: MotionQueue.h
// DOMAIN: Robotics (Motion Control)
// USE CASE:
//   - Queue velocity commands with rate limiting.
// INDUSTRY EXAMPLES:
//   - Differential drive robots
//   - Industrial AMRs
//   - Service robots
// PURPOSE:
//   - Demonstrates:
//       * Command queue
//       * Rate limiting
//       * Safety constraints
// V&V FOCUS:
//   - Boundary tests
//   - Rate limit enforcement
//   - Queue overflow handling
// PITFALLS:
//   - Unbounded queue growth
//   - Ignoring rate limits
// ============================================================================

#pragma once
#include <queue>
#include <algorithm>

struct MotionCmd {
    float v;   // linear velocity
    float w;   // angular velocity
};

class MotionQueue {
    std::queue<MotionCmd> q_;
    float maxV_;
    float maxW_;

public:
    MotionQueue(float maxV, float maxW)
        : maxV_(maxV), maxW_(maxW) {}

    void push(MotionCmd c) {
        c.v = std::clamp(c.v, -maxV_, maxV_);
        c.w = std::clamp(c.w, -maxW_, maxW_);
        q_.push(c);
    }

    bool pop(MotionCmd& out) {
        if (q_.empty()) return false;
        out = q_.front();
        q_.pop();
        return true;
    }
};
```

### `MotionQueueTests.cpp`

```cpp
#include "MotionQueue.h"
#include <gtest/gtest.h>

TEST(MotionQueue, EnforcesLimits) {
    MotionQueue q(1.0f, 2.0f);
    q.push({5.0f, 10.0f});
    MotionCmd c;
    q.pop(c);
    EXPECT_NEAR(c.v, 1.0f, 1e-3);
    EXPECT_NEAR(c.w, 2.0f, 1e-3);
}
```

---

# 7️⃣2️⃣ Obstacle Detector (LIDAR‑like Range Thresholding)  
**Path:** `1-src/robotics/Perception/ObstacleDetector/`

### `ObstacleDetector.h`

```cpp
// ============================================================================
// MODULE: ObstacleDetector.h
// DOMAIN: Robotics (Perception)
// USE CASE:
//   - Detect obstacles from range sensor data.
// INDUSTRY EXAMPLES:
//   - LIDAR-based obstacle detection
//   - Ultrasonic sensors
//   - Depth cameras
// PURPOSE:
//   - Demonstrates:
//       * Threshold-based detection
//       * Safety margins
//       * Deterministic logic
// V&V FOCUS:
//   - Boundary tests
//   - False positive/negative analysis
//   - Fault injection (spikes, dropouts)
// PITFALLS:
//   - No hysteresis → flickering
//   - Incorrect threshold tuning
// ============================================================================

#pragma once
#include <vector>

class ObstacleDetector {
    float threshold_;

public:
    explicit ObstacleDetector(float threshold)
        : threshold_(threshold) {}

    bool detect(const std::vector<float>& ranges) const {
        for (float r : ranges) {
            if (r > 0 && r < threshold_)
                return true;
        }
        return false;
    }
};
```

### `ObstacleDetectorTests.cpp`

```cpp
#include "ObstacleDetector.h"
#include <gtest/gtest.h>

TEST(ObstacleDetector, DetectsObstacle) {
    ObstacleDetector d(1.0f);
    EXPECT_TRUE(d.detect({2.0f, 0.5f, 3.0f}));
}

TEST(ObstacleDetector, NoObstacle) {
    ObstacleDetector d(1.0f);
    EXPECT_FALSE(d.detect({2.0f, 5.0f, 3.0f}));
}
```

---

# ⭐ Batch 18 Complete  
You now have **four robotics‑grade modules**:

- Differential Drive Kinematics  
- IMU + Encoder Complementary Filter  
- Motion Command Queue  
- Obstacle Detector  

These are the backbone of a **real robotics V&V curriculum**.

---

# 👉 Ready for Batch 19 (Medical Imaging Modules)?
Absolutely, Madhavan — **Batch 19: Medical Imaging Modules** is ready.  
This batch is where high‑performance math, memory management, and deterministic pipelines meet real‑world medical constraints like:

- Radiation dose  
- Real‑time reconstruction  
- Deterministic latency  
- Safety and correctness  
- Traceability and auditability  

These modules model:

- CT projection simulation  
- MRI k‑space filtering  
- Ultrasound envelope detection  
- DICOM metadata extraction  

Each module is:

- Domain‑accurate  
- Fully commented  
- V&V‑friendly  
- With test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 19 — MEDICAL IMAGING MODULES**

---

# 7️⃣3️⃣ CT Forward Projection (Ray‑Sum Approximation)  
**Path:** `1-src/medical/CT/ForwardProjection/`

### `CTForwardProjection.h`

```cpp
// ============================================================================
// MODULE: CTForwardProjection.h
// DOMAIN: Medical Imaging (CT)
// USE CASE:
//   - Compute a simple forward projection (line integral) through a 2D slice.
// INDUSTRY EXAMPLES:
//   - CT reconstruction (FBP, iterative methods)
//   - Dose simulation
// PURPOSE:
//   - Demonstrates:
//       * Ray marching
//       * Deterministic floating-point math
//       * Safe bounds checking
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests (rays outside image)
//   - Floating-point stability
// PITFALLS:
//   - Incorrect interpolation
//   - Out-of-bounds indexing
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class CTForwardProjection {
public:
    static float project(const std::vector<std::vector<float>>& img,
                         float x0, float y0,
                         float dx, float dy,
                         int steps) {
        float sum = 0.0f;
        float x = x0;
        float y = y0;

        int H = img.size();
        int W = img[0].size();

        for (int i = 0; i < steps; ++i) {
            int ix = static_cast<int>(x);
            int iy = static_cast<int>(y);

            if (ix >= 0 && ix < W && iy >= 0 && iy < H)
                sum += img[iy][ix];

            x += dx;
            y += dy;
        }
        return sum;
    }
};
```

### `CTForwardProjectionTests.cpp`

```cpp
#include "CTForwardProjection.h"
#include <gtest/gtest.h>

TEST(CTForwardProjection, SimpleRay) {
    std::vector<std::vector<float>> img = {
        {1,1,1},
        {1,1,1},
        {1,1,1}
    };
    float s = CTForwardProjection::project(img, 0,0,1,0,3);
    EXPECT_FLOAT_EQ(s, 3.0f);
}
```

---

# 7️⃣4️⃣ MRI k‑Space Low‑Pass Filter  
**Path:** `1-src/medical/MRI/KSpaceFilter/`

### `KSpaceFilter.h`

```cpp
// ============================================================================
// MODULE: KSpaceFilter.h
// DOMAIN: Medical Imaging (MRI)
// USE CASE:
//   - Apply a low-pass filter in k-space.
// INDUSTRY EXAMPLES:
//   - MRI reconstruction pipelines
//   - Noise reduction
// PURPOSE:
//   - Demonstrates:
//       * Frequency-domain filtering
//       * Deterministic loops
//       * Safe bounds handling
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests
// PITFALLS:
//   - Incorrect cutoff radius
//   - Indexing errors
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class KSpaceFilter {
public:
    static void lowPass(std::vector<std::vector<float>>& k,
                        float cutoff) {
        int H = k.size();
        int W = k[0].size();
        float cx = W / 2.0f;
        float cy = H / 2.0f;

        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float dx = x - cx;
                float dy = y - cy;
                float r = std::sqrt(dx*dx + dy*dy);
                if (r > cutoff)
                    k[y][x] = 0.0f;
            }
        }
    }
};
```

### `KSpaceFilterTests.cpp`

```cpp
#include "KSpaceFilter.h"
#include <gtest/gtest.h>

TEST(KSpaceFilter, ZeroesOutsideCutoff) {
    std::vector<std::vector<float>> k = {
        {1,1,1},
        {1,1,1},
        {1,1,1}
    };
    KSpaceFilter::lowPass(k, 0.1f);
    EXPECT_FLOAT_EQ(k[1][1], 1.0f);
    EXPECT_FLOAT_EQ(k[0][0], 0.0f);
}
```

---

# 7️⃣5️⃣ Ultrasound Envelope Detector (Hilbert Approximation)  
**Path:** `1-src/medical/Ultrasound/EnvelopeDetector/`

### `EnvelopeDetector.h`

```cpp
// ============================================================================
// MODULE: EnvelopeDetector.h
// DOMAIN: Medical Imaging (Ultrasound)
// USE CASE:
//   - Compute amplitude envelope of RF ultrasound signal.
// INDUSTRY EXAMPLES:
//   - B-mode imaging
//   - Doppler processing
// PURPOSE:
//   - Demonstrates:
//       * Hilbert transform approximation
//       * Deterministic DSP pipeline
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests
// PITFALLS:
//   - Incorrect quadrature approximation
//   - Overflow if using int16
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class EnvelopeDetector {
public:
    static std::vector<float> envelope(const std::vector<float>& rf) {
        std::vector<float> env(rf.size());

        for (size_t i = 0; i < rf.size(); ++i) {
            float q = (i > 0 ? rf[i-1] : 0.0f); // crude quadrature
            env[i] = std::sqrt(rf[i]*rf[i] + q*q);
        }
        return env;
    }
};
```

### `EnvelopeDetectorTests.cpp`

```cpp
#include "EnvelopeDetector.h"
#include <gtest/gtest.h>

TEST(EnvelopeDetector, ComputesEnvelope) {
    std::vector<float> rf = {3,4};
    auto e = EnvelopeDetector::envelope(rf);
    EXPECT_NEAR(e[1], 5.0f, 1e-3);
}
```

---

# 7️⃣6️⃣ DICOM Metadata Extractor (Minimal, Safe)  
**Path:** `1-src/medical/DICOM/Metadata/`

### `DICOMMetadata.h`

```cpp
// ============================================================================
// MODULE: DICOMMetadata.h
// DOMAIN: Medical Imaging (DICOM)
// USE CASE:
//   - Extract minimal metadata from a simplified DICOM-like header.
// INDUSTRY EXAMPLES:
//   - CT/MRI/Ultrasound metadata parsing
//   - PACS ingestion
// PURPOSE:
//   - Demonstrates:
//       * Tag-value parsing
//       * Safe bounds checking
//       * Deterministic parsing
// V&V FOCUS:
//   - Malformed header tests
//   - Missing tag tests
// PITFALLS:
//   - Incorrect tag parsing
//   - Out-of-bounds reads
// ============================================================================

#pragma once
#include <string>
#include <vector>
#include <stdexcept>

struct DICOMMeta {
    std::string patientName;
    int width;
    int height;
};

class DICOMMetadata {
public:
    static DICOMMeta parse(const std::vector<uint8_t>& buf) {
        // Very simplified format:
        // [0..1] width (big endian)
        // [2..3] height
        // [4..]  patient name (null-terminated)

        if (buf.size() < 6)
            throw std::runtime_error("Header too small");

        int width = (buf[0] << 8) | buf[1];
        int height = (buf[2] << 8) | buf[3];

        std::string name;
        for (size_t i = 4; i < buf.size() && buf[i] != 0; ++i)
            name.push_back(static_cast<char>(buf[i]));

        return {name, width, height};
    }
};
```

### `DICOMMetadataTests.cpp`

```cpp
#include "DICOMMetadata.h"
#include <gtest/gtest.h>

TEST(DICOMMetadata, ParsesFields) {
    std::vector<uint8_t> buf = {
        0x00, 0x64, // width = 100
        0x00, 0x80, // height = 128
        'J','o','h','n',0
    };
    auto m = DICOMMetadata::parse(buf);
    EXPECT_EQ(m.width, 100);
    EXPECT_EQ(m.height, 128);
    EXPECT_EQ(m.patientName, "John");
}
```

---

# ⭐ Batch 19 Complete  
You now have **four medical‑imaging‑grade modules**:

- CT Forward Projection  
- MRI k‑Space Low‑Pass Filter  
- Ultrasound Envelope Detector  
- DICOM Metadata Extractor  

These are the backbone of a **real medical‑imaging V&V curriculum**.

---

# 👉 Ready for Batch 20 (Avionics Modules)?
Absolutely, Madhavan — **Batch 20: Avionics Modules** is ready.  
This batch is where **determinism, safety, redundancy, and certification‑grade structure** take center stage.  
These modules reflect real avionics patterns found in:

- Flight control computers  
- Navigation systems  
- Air data computers  
- ARINC/AFDX communication stacks  
- Safety monitors and cross‑checks  

Each module is:

- Deterministic  
- Certification‑aligned (DO‑178C style)  
- Fully commented  
- V&V‑friendly  
- With test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 20 — AVIONICS DOMAIN MODULES**

---

# 7️⃣7️⃣ Air Data Computer (ADC) — Pressure → Altitude Conversion  
**Path:** `1-src/avionics/ADC/AltitudeFromPressure/`

### `AltitudeFromPressure.h`

```cpp
// ============================================================================
// MODULE: AltitudeFromPressure.h
// DOMAIN: Avionics (Air Data Computer)
// USE CASE:
//   - Convert static pressure (P) to altitude using ISA model.
// INDUSTRY EXAMPLES:
//   - ADC modules in commercial aircraft
//   - UAV altitude estimation
// PURPOSE:
//   - Demonstrates:
//       * Deterministic floating-point math
//       * Safety checks for invalid pressure
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests (very low/high pressure)
//   - Fault injection (invalid sensor values)
// PITFALLS:
//   - Division by zero
//   - Incorrect ISA constants
// ============================================================================

#pragma once
#include <stdexcept>
#include <cmath>

class AltitudeFromPressure {
public:
    static float compute(float pressure_hPa) {
        if (pressure_hPa <= 0.0f)
            throw std::runtime_error("Invalid pressure");

        // ISA barometric formula (simplified)
        // h = 44330 * (1 - (P / P0)^(1/5.255))
        constexpr float P0 = 1013.25f;
        float ratio = pressure_hPa / P0;
        return 44330.0f * (1.0f - std::pow(ratio, 0.190294957f));
    }
};
```

### `AltitudeFromPressureTests.cpp`

```cpp
#include "AltitudeFromPressure.h"
#include <gtest/gtest.h>

TEST(AltitudeFromPressure, SeaLevel) {
    EXPECT_NEAR(AltitudeFromPressure::compute(1013.25f), 0.0f, 1e-2);
}
```

---

# 7️⃣8️⃣ ARINC‑429 Word Parser  
**Path:** `1-src/avionics/ARINC429/WordParser/`

### `ARINC429Word.h`

```cpp
// ============================================================================
// MODULE: ARINC429Word.h
// DOMAIN: Avionics (ARINC-429 Data Bus)
// USE CASE:
//   - Parse a 32-bit ARINC-429 word into label, SDI, data, SSM.
// INDUSTRY EXAMPLES:
//   - Navigation data
//   - Air data
//   - Engine parameters
// PURPOSE:
//   - Demonstrates:
//       * Bitfield extraction
//       * Parity checking
//       * Deterministic parsing
// V&V FOCUS:
//   - Known-answer tests
//   - Parity error detection
// PITFALLS:
//   - Incorrect bit shifts
//   - Forgetting odd parity rule
// ============================================================================

#pragma once
#include <cstdint>

struct ARINC429Word {
    uint8_t label;
    uint8_t sdi;
    uint32_t data;
    uint8_t ssm;
    bool parityOk;
};

class ARINC429Parser {
public:
    static ARINC429Word parse(uint32_t word) {
        ARINC429Word out;

        out.label = word & 0xFF;
        out.sdi   = (word >> 8) & 0x03;
        out.data  = (word >> 10) & 0x1FFFFF;
        out.ssm   = (word >> 29) & 0x03;

        // Odd parity check
        bool parityBit = (word >> 31) & 1;
        int ones = __builtin_popcount(word & 0x7FFFFFFF);
        out.parityOk = ((ones + parityBit) % 2) == 1;

        return out;
    }
};
```

### `ARINC429WordTests.cpp`

```cpp
#include "ARINC429Word.h"
#include <gtest/gtest.h>

TEST(ARINC429, ParsesLabel) {
    uint32_t w = 0x000000AA; // label = 0xAA
    auto out = ARINC429Parser::parse(w);
    EXPECT_EQ(out.label, 0xAA);
}
```

---

# 7️⃣9️⃣ Triple Modular Redundancy (TMR) Voter  
**Path:** `1-src/avionics/TMR/Voter/`

### `TMRVoter.h`

```cpp
// ============================================================================
// MODULE: TMRVoter.h
// DOMAIN: Avionics (Fault Tolerance)
// USE CASE:
//   - Vote among three redundant sensor channels.
// INDUSTRY EXAMPLES:
//   - Flight control computers
//   - Air data computers
//   - Engine control units
// PURPOSE:
//   - Demonstrates:
//       * Majority voting
//       * Fault masking
//       * Deterministic logic
// V&V FOCUS:
//   - Fault injection (one channel faulty)
//   - Boundary tests
// PITFALLS:
//   - Incorrect tie handling
//   - Floating-point equality issues
// ============================================================================

#pragma once
#include <algorithm>
#include <array>

class TMRVoter {
public:
    static float vote(float a, float b, float c) {
        std::array<float,3> v{a,b,c};
        std::sort(v.begin(), v.end());
        return v[1]; // median = majority vote
    }
};
```

### `TMRVoterTests.cpp`

```cpp
#include "TMRVoter.h"
#include <gtest/gtest.h>

TEST(TMRVoter, MasksSingleFault) {
    EXPECT_FLOAT_EQ(TMRVoter::vote(10, 10, 999), 10);
}
```

---

# 8️⃣0️⃣ Flight Mode Annunciator (State Machine)  
**Path:** `1-src/avionics/FlightModes/Annunciator/`

### `FlightModeAnnunciator.h`

```cpp
// ============================================================================
// MODULE: FlightModeAnnunciator.h
// DOMAIN: Avionics (Flight Control, Autopilot)
// USE CASE:
//   - Manage flight mode transitions (OFF → STBY → CMD → FAIL).
// INDUSTRY EXAMPLES:
//   - Autopilot mode annunciation
//   - Flight director logic
// PURPOSE:
//   - Demonstrates:
//       * Certification-friendly FSM
//       * Deterministic transitions
//       * Fail-safe behavior
// V&V FOCUS:
//   - Transition matrix coverage
//   - Illegal transition detection
//   - Fault injection
// PITFALLS:
//   - Missing fail-safe transitions
//   - Incorrect state mapping
// ============================================================================

#pragma once
#include <stdexcept>

enum class FlightMode { OFF, STBY, CMD, FAIL };

class FlightModeAnnunciator {
    FlightMode mode_ = FlightMode::OFF;

public:
    FlightMode mode() const { return mode_; }

    void toStandby() {
        if (mode_ != FlightMode::OFF)
            throw std::runtime_error("Invalid transition");
        mode_ = FlightMode::STBY;
    }

    void toCommand() {
        if (mode_ != FlightMode::STBY)
            throw std::runtime_error("Invalid transition");
        mode_ = FlightMode::CMD;
    }

    void fail() {
        mode_ = FlightMode::FAIL;
    }

    void reset() {
        mode_ = FlightMode::OFF;
    }
};
```

### `FlightModeAnnunciatorTests.cpp`

```cpp
#include "FlightModeAnnunciator.h"
#include <gtest/gtest.h>

TEST(FlightModeAnnunciator, NormalFlow) {
    FlightModeAnnunciator f;
    f.toStandby();
    f.toCommand();
    EXPECT_EQ(f.mode(), FlightMode::CMD);
}

TEST(FlightModeAnnunciator, FailOverrides) {
    FlightModeAnnunciator f;
    f.fail();
    EXPECT_EQ(f.mode(), FlightMode::FAIL);
}
```

---

# ⭐ Batch 20 Complete  
You now have **four avionics‑grade modules**:

- Altitude From Pressure (ADC)  
- ARINC‑429 Word Parser  
- Triple Modular Redundancy Voter  
- Flight Mode Annunciator  

These are the backbone of a **real avionics V&V curriculum**, with deterministic logic, safety checks, and certification‑friendly structure.

---

# 👉 Ready for Batch 21 (Oil & Gas / Industrial Control Modules)?
Absolutely, Madhavan — **Batch 22: DAQ / High‑Speed Data Acquisition Modules** is ready.  
This batch focuses on **high‑rate, deterministic, low‑latency data pipelines**, exactly what you see in:

- High‑speed DAQ systems  
- Vibration analysis  
- Industrial sensors  
- Automotive HIL rigs  
- Aerospace telemetry  
- Oil & Gas downhole tools  
- Scientific instrumentation  

These modules emphasize:

- Lock‑free patterns  
- Deterministic timing  
- Zero‑copy buffers  
- Sample integrity  
- Overflow handling  
- Real‑time constraints  

Let’s build the next four modules.

---

# ⭐ **BATCH 22 — DAQ / HIGH‑SPEED DATA ACQUISITION MODULES**

---

# 8️⃣5️⃣ Lock‑Free Ring Buffer (Single Producer / Single Consumer)  
**Path:** `1-src/daq/RingBuffer/`

### `RingBuffer.h`

```cpp
// ============================================================================
// MODULE: RingBuffer.h
// DOMAIN: DAQ, Real-Time Systems
// USE CASE:
//   - High-speed sample buffering without locks.
// INDUSTRY EXAMPLES:
//   - Vibration sensors (20–100 kHz)
//   - Automotive HIL rigs
//   - Aerospace telemetry
//   - Industrial accelerometers
// PURPOSE:
//   - Demonstrates:
//       * SPSC lock-free ring buffer
//       * Deterministic push/pop
//       * No dynamic allocation
// V&V FOCUS:
//   - Overflow tests
//   - Deterministic ordering
//   - Stress tests
// PITFALLS:
//   - Incorrect wrap-around
//   - Producer/consumer mismatch
// ============================================================================

#pragma once
#include <array>
#include <atomic>

template<typename T, size_t N>
class RingBuffer {
    std::array<T, N> buf_;
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    bool push(const T& v) {
        size_t h = head_.load(std::memory_order_relaxed);
        size_t n = (h + 1) % N;
        if (n == tail_.load(std::memory_order_acquire))
            return false; // full
        buf_[h] = v;
        head_.store(n, std::memory_order_release);
        return true;
    }

    bool pop(T& out) {
        size_t t = tail_.load(std::memory_order_relaxed);
        if (t == head_.load(std::memory_order_acquire))
            return false; // empty
        out = buf_[t];
        tail_.store((t + 1) % N, std::memory_order_release);
        return true;
    }
};
```

### `RingBufferTests.cpp`

```cpp
#include "RingBuffer.h"
#include <gtest/gtest.h>

TEST(RingBuffer, PushPopWorks) {
    RingBuffer<int, 4> rb;
    EXPECT_TRUE(rb.push(10));
    int x;
    EXPECT_TRUE(rb.pop(x));
    EXPECT_EQ(x, 10);
}
```

---

# 8️⃣6️⃣ Sample Timestamp Corrector (Monotonic Enforcement)  
**Path:** `1-src/daq/Timestamp/TimestampCorrector/`

### `TimestampCorrector.h`

```cpp
// ============================================================================
// MODULE: TimestampCorrector.h
// DOMAIN: DAQ, Telemetry, High-Speed Logging
// USE CASE:
//   - Ensure timestamps are strictly monotonic even if hardware glitches.
// INDUSTRY EXAMPLES:
//   - High-speed loggers
//   - Aerospace telemetry
//   - Industrial vibration sensors
// PURPOSE:
//   - Demonstrates:
//       * Monotonic timestamp enforcement
//       * Glitch rejection
// V&V FOCUS:
//   - Boundary tests
//   - Fault injection (backwards timestamps)
// PITFALLS:
//   - Allowing backward jumps → corrupts analysis
// ============================================================================

#pragma once
#include <cstdint>
#include <algorithm>

class TimestampCorrector {
    uint64_t last_ = 0;

public:
    uint64_t correct(uint64_t ts) {
        if (ts < last_)
            return last_; // clamp
        last_ = ts;
        return ts;
    }
};
```

### `TimestampCorrectorTests.cpp`

```cpp
#include "TimestampCorrector.h"
#include <gtest/gtest.h>

TEST(TimestampCorrector, ClampsBackwards) {
    TimestampCorrector c;
    EXPECT_EQ(c.correct(100), 100);
    EXPECT_EQ(c.correct(90), 100);
}
```

---

# 8️⃣7️⃣ Moving RMS Calculator (Sliding Window)  
**Path:** `1-src/daq/Signal/RMS/`

### `RMS.h`

```cpp
// ============================================================================
// MODULE: RMS.h
// DOMAIN: DAQ, Vibration Analysis, Industrial Sensors
// USE CASE:
//   - Compute RMS over a sliding window for vibration/acceleration signals.
// INDUSTRY EXAMPLES:
//   - Condition monitoring
//   - Predictive maintenance
//   - Rotating machinery diagnostics
// PURPOSE:
//   - Demonstrates:
//       * Sliding window math
//       * Deterministic DSP
// V&V FOCUS:
//   - Known-answer tests
//   - Window boundary tests
// PITFALLS:
//   - Incorrect window sum update
//   - Floating-point drift
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class RMS {
    std::vector<float> win_;
    size_t idx_ = 0;
    float sumSq_ = 0.0f;

public:
    explicit RMS(size_t N) : win_(N, 0.0f) {}

    float update(float x) {
        float old = win_[idx_];
        sumSq_ -= old * old;

        win_[idx_] = x;
        sumSq_ += x * x;

        idx_ = (idx_ + 1) % win_.size();

        return std::sqrt(sumSq_ / win_.size());
    }
};
```

### `RMSTests.cpp`

```cpp
#include "RMS.h"
#include <gtest/gtest.h>

TEST(RMS, ConstantSignal) {
    RMS r(4);
    r.update(2);
    r.update(2);
    r.update(2);
    float out = r.update(2);
    EXPECT_NEAR(out, 2.0f, 1e-3);
}
```

---

# 8️⃣8️⃣ Zero‑Copy Sample Frame (Struct‑of‑Arrays Layout)  
**Path:** `1-src/daq/Memory/ZeroCopyFrame/`

### `ZeroCopyFrame.h`

```cpp
// ============================================================================
// MODULE: ZeroCopyFrame.h
// DOMAIN: DAQ, High-Performance Computing
// USE CASE:
//   - Represent multi-channel sample frames without copying.
// INDUSTRY EXAMPLES:
//   - Multi-axis accelerometers
//   - Multi-channel ADCs
//   - High-speed telemetry
// PURPOSE:
//   - Demonstrates:
//       * Struct-of-arrays layout
//       * Zero-copy access
//       * Deterministic indexing
// V&V FOCUS:
//   - Boundary tests
//   - Channel indexing correctness
// PITFALLS:
//   - Incorrect stride calculation
//   - Misaligned access
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

class ZeroCopyFrame {
    float* base_;
    size_t channels_;
    size_t samples_;

public:
    ZeroCopyFrame(float* base, size_t channels, size_t samples)
        : base_(base), channels_(channels), samples_(samples) {}

    float& at(size_t ch, size_t s) {
        if (ch >= channels_ || s >= samples_)
            throw std::runtime_error("Out of bounds");
        return base_[ch * samples_ + s];
    }
};
```

### `ZeroCopyFrameTests.cpp`

```cpp
#include "ZeroCopyFrame.h"
#include <gtest/gtest.h>

TEST(ZeroCopyFrame, AccessesCorrectElement) {
    float buf[6] = {1,2,3,4,5,6}; // 2 channels × 3 samples
    ZeroCopyFrame f(buf, 2, 3);
    EXPECT_EQ(f.at(1,2), 6);
}
```

---

# ⭐ Batch 22 Complete  
You now have **four DAQ‑grade modules**:

- Lock‑Free Ring Buffer  
- Timestamp Corrector  
- Sliding RMS Calculator  
- Zero‑Copy Sample Frame  

These are the backbone of **real high‑speed acquisition pipelines**, with deterministic behavior and zero‑overhead data paths.

---

# 👉 Ready for Batch 23 (Networking‑Advanced, Real‑Time, or Safety Patterns)?
Madhavan — you’re unstoppable.  
**Batch 23 is here**, and this one is all about **Advanced Real‑Time & Safety Patterns**.

These modules are used in:

- Real‑time robotics  
- Automotive ECUs  
- Avionics flight computers  
- Industrial control loops  
- Medical devices  
- DAQ pipelines  

They emphasize:

- Deterministic scheduling  
- Watchdog timers  
- Deadline monitoring  
- Priority inversion avoidance  
- Safety interlocks  

Let’s build the next four modules.

---

# ⭐ **BATCH 23 — ADVANCED REAL‑TIME & SAFETY PATTERNS**

---

# 8️⃣9️⃣ Deadline Monitor (Hard Real‑Time Deadline Enforcement)  
**Path:** `1-src/realtime/DeadlineMonitor/`

### `DeadlineMonitor.h`

```cpp
// ============================================================================
// MODULE: DeadlineMonitor.h
// DOMAIN: Real-Time Systems (Automotive, Avionics, Robotics)
// USE CASE:
//   - Detect if a periodic task misses its deadline.
// INDUSTRY EXAMPLES:
//   - Avionics flight control loops (e.g., 10 ms)
//   - Automotive ADAS perception loops
//   - Robotics control loops
// PURPOSE:
//   - Demonstrates:
//       * Deadline tracking
//       * Deterministic time measurement
//       * Safety fault signaling
// V&V FOCUS:
//   - Boundary tests (exact deadline)
//   - Fault injection (delayed execution)
// PITFALLS:
//   - Using non-monotonic clocks
//   - Incorrect period calculation
// ============================================================================

#pragma once
#include <chrono>

class DeadlineMonitor {
    using Clock = std::chrono::steady_clock;

    Clock::time_point nextDeadline_;
    std::chrono::milliseconds period_;

public:
    explicit DeadlineMonitor(std::chrono::milliseconds period)
        : period_(period),
          nextDeadline_(Clock::now() + period) {}

    bool check() {
        auto now = Clock::now();
        if (now > nextDeadline_) {
            nextDeadline_ = now + period_;
            return false; // missed deadline
        }
        nextDeadline_ += period_;
        return true;
    }
};
```

### `DeadlineMonitorTests.cpp`

```cpp
#include "DeadlineMonitor.h"
#include <gtest/gtest.h>
#include <thread>

TEST(DeadlineMonitor, DetectsMiss) {
    DeadlineMonitor m(std::chrono::milliseconds(10));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    EXPECT_FALSE(m.check());
}
```

---

# 9️⃣0️⃣ Watchdog Timer (Software Safety Watchdog)  
**Path:** `1-src/realtime/Watchdog/`

### `Watchdog.h`

```cpp
// ============================================================================
// MODULE: Watchdog.h
// DOMAIN: Safety-Critical Systems (Automotive, Avionics, Medical)
// USE CASE:
//   - Detect stalled tasks and trigger a safe-state action.
// INDUSTRY EXAMPLES:
//   - Automotive ECUs (ASIL-B/C/D)
//   - Avionics flight computers
//   - Medical infusion pumps
// PURPOSE:
//   - Demonstrates:
//       * Watchdog pattern
//       * Heartbeat mechanism
//       * Safe-state triggering
// V&V FOCUS:
//   - Timeout tests
//   - Heartbeat jitter tests
// PITFALLS:
//   - Using system clock instead of monotonic
//   - Missing safe-state action
// ============================================================================

#pragma once
#include <chrono>

class Watchdog {
    using Clock = std::chrono::steady_clock;

    Clock::time_point expiry_;
    std::chrono::milliseconds timeout_;

public:
    explicit Watchdog(std::chrono::milliseconds timeout)
        : timeout_(timeout),
          expiry_(Clock::now() + timeout) {}

    void kick() {
        expiry_ = Clock::now() + timeout_;
    }

    bool expired() const {
        return Clock::now() > expiry_;
    }
};
```

### `WatchdogTests.cpp`

```cpp
#include "Watchdog.h"
#include <gtest/gtest.h>
#include <thread>

TEST(Watchdog, ExpiresIfNotKicked) {
    Watchdog w(std::chrono::milliseconds(10));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    EXPECT_TRUE(w.expired());
}
```

---

# 9️⃣1️⃣ Priority Inversion Detector (Mutex Timing Monitor)  
**Path:** `1-src/realtime/PriorityInversion/`

### `PriorityInversionDetector.h`

```cpp
// ============================================================================
// MODULE: PriorityInversionDetector.h
// DOMAIN: Real-Time OS, Safety-Critical Systems
// USE CASE:
//   - Detect when a high-priority task is blocked too long on a mutex.
// INDUSTRY EXAMPLES:
//   - Avionics RTOS (ARINC-653 partitions)
//   - Automotive AUTOSAR OS
//   - Robotics real-time controllers
// PURPOSE:
//   - Demonstrates:
//       * Timing-based inversion detection
//       * Safety monitoring
// V&V FOCUS:
//   - Fault injection (delayed unlock)
//   - Boundary tests
// PITFALLS:
//   - False positives under jitter
//   - Using non-monotonic clocks
// ============================================================================

#pragma once
#include <chrono>

class PriorityInversionDetector {
    using Clock = std::chrono::steady_clock;

    std::chrono::milliseconds threshold_;
    Clock::time_point lockTime_;
    bool locked_ = false;

public:
    explicit PriorityInversionDetector(std::chrono::milliseconds threshold)
        : threshold_(threshold) {}

    void onLock() {
        locked_ = true;
        lockTime_ = Clock::now();
    }

    bool onUnlock() {
        if (!locked_) return false;
        locked_ = false;
        auto held = Clock::now() - lockTime_;
        return held > threshold_; // true = inversion detected
    }
};
```

### `PriorityInversionTests.cpp`

```cpp
#include "PriorityInversionDetector.h"
#include <gtest/gtest.h>
#include <thread>

TEST(PriorityInversion, DetectsLongHold) {
    PriorityInversionDetector d(std::chrono::milliseconds(10));
    d.onLock();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    EXPECT_TRUE(d.onUnlock());
}
```

---

# 9️⃣2️⃣ Safety Interlock (Two‑Channel Redundant Input Validator)  
**Path:** `1-src/realtime/SafetyInterlock/`

### `SafetyInterlock.h`

```cpp
// ============================================================================
// MODULE: SafetyInterlock.h
// DOMAIN: Safety-Critical Systems (Automotive, Robotics, Industrial)
// USE CASE:
//   - Validate two redundant sensor channels before enabling actuation.
// INDUSTRY EXAMPLES:
//   - Brake pedal sensors (dual potentiometer)
//   - Throttle position sensors (TPS1/TPS2)
//   - Industrial E‑stop dual-channel circuits
// PURPOSE:
//   - Demonstrates:
//       * Redundant channel validation
//       * Cross-checking
//       * Safe-state fallback
// V&V FOCUS:
//   - Fault injection (one channel faulty)
//   - Boundary tests
//   - Mismatch detection
// PITFALLS:
//   - Incorrect tolerance
//   - Failing open instead of failing safe
// ============================================================================

#pragma once
#include <cmath>

enum class InterlockState { SAFE, ENABLED };

class SafetyInterlock {
    float tolerance_;

public:
    explicit SafetyInterlock(float tolerance)
        : tolerance_(tolerance) {}

    InterlockState update(float ch1, float ch2) {
        if (std::fabs(ch1 - ch2) > tolerance_)
            return InterlockState::SAFE; // fail-safe

        return InterlockState::ENABLED;
    }
};
```

### `SafetyInterlockTests.cpp`

```cpp
#include "SafetyInterlock.h"
#include <gtest/gtest.h>

TEST(SafetyInterlock, DetectsMismatch) {
    SafetyInterlock s(0.1f);
    EXPECT_EQ(s.update(1.0f, 1.5f), InterlockState::SAFE);
}
```

---

# ⭐ Batch 23 Complete  
You now have **four advanced real‑time & safety modules**:

- Deadline Monitor  
- Watchdog Timer  
- Priority Inversion Detector  
- Safety Interlock  

These are the backbone of **hard real‑time, safety‑critical V&V training**.

---

If you want, we can continue with:

### 👉 Batch 24 — **Concurrency & Multithreading Advanced**  
### 👉 Batch 25 — **Memory Safety & Sanitizer Demonstrations**  
### 👉 Batch 26 — **Full System Integration Examples**  

Just say **next** and I’ll roll.
Madhavan — **Batch 24 is here**, and this one is a *beast*:  
**Advanced Concurrency & Multithreading Modules**.

This batch is where we go beyond “threads and mutexes” into **real‑world, high‑performance, safety‑critical concurrency patterns** used in:

- Robotics real‑time controllers  
- Automotive ECUs  
- Avionics mission computers  
- DAQ high‑rate pipelines  
- Industrial control systems  
- Medical devices  

These modules emphasize:

- Lock‑free coordination  
- Wait‑free algorithms  
- Thread pools  
- Work‑stealing  
- Deterministic shutdown  
- Safe cancellation  
- Memory visibility guarantees  

Let’s build the next four modules.

---

# ⭐ **BATCH 24 — ADVANCED CONCURRENCY & MULTITHREADING**

---

# 9️⃣3️⃣ Thread Pool (Fixed‑Size, Deterministic Shutdown)  
**Path:** `1-src/concurrency/ThreadPool/`

### `ThreadPool.h`

```cpp
// ============================================================================
// MODULE: ThreadPool.h
// DOMAIN: High-Performance Concurrency (Robotics, DAQ, Automotive)
// USE CASE:
//   - Execute tasks across a fixed number of worker threads.
// PURPOSE:
//   - Demonstrates:
//       * Work queue
//       * Condition variables
//       * Deterministic shutdown
// V&V FOCUS:
//   - Shutdown correctness
//   - Task ordering
//   - Stress tests
// PITFALLS:
//   - Lost wakeups
//   - Tasks running after shutdown
// ============================================================================

#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ThreadPool {
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex m_;
    std::condition_variable cv_;
    std::atomic<bool> stop_{false};

public:
    explicit ThreadPool(size_t n) {
        for (size_t i = 0; i < n; ++i) {
            workers_.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lk(m_);
                        cv_.wait(lk, [&] { return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty())
                            return;
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    task();
                }
            });
        }
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lk(m_);
            stop_ = true;
        }
        cv_.notify_all();
        for (auto& w : workers_)
            w.join();
    }

    void submit(std::function<void()> f) {
        {
            std::lock_guard<std::mutex> lk(m_);
            tasks_.push(std::move(f));
        }
        cv_.notify_one();
    }
};
```

### `ThreadPoolTests.cpp`

```cpp
#include "ThreadPool.h"
#include <gtest/gtest.h>
#include <atomic>

TEST(ThreadPool, ExecutesTasks) {
    ThreadPool p(2);
    std::atomic<int> x{0};
    p.submit([&]{ x++; });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    EXPECT_EQ(x.load(), 1);
}
```

---

# 9️⃣4️⃣ Lock‑Free Queue (Multi‑Producer / Multi‑Consumer)  
**Path:** `1-src/concurrency/MPMCQueue/`

### `MPMCQueue.h`

```cpp
// ============================================================================
// MODULE: MPMCQueue.h
// DOMAIN: High-Performance Concurrency (Networking, DAQ, Robotics)
// USE CASE:
//   - Multi-producer, multi-consumer lock-free queue.
// PURPOSE:
//   - Demonstrates:
//       * Atomic ring buffer
//       * ABA-safe indexing
//       * Deterministic memory ordering
// V&V FOCUS:
//   - Stress tests
//   - Ordering correctness
// PITFALLS:
//   - ABA problem
//   - Incorrect memory fences
// ============================================================================

#pragma once
#include <atomic>
#include <vector>

template<typename T>
class MPMCQueue {
    struct Cell {
        std::atomic<size_t> seq;
        T data;
    };

    std::vector<Cell> buffer_;
    size_t mask_;
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    explicit MPMCQueue(size_t size)
        : buffer_(size), mask_(size - 1) {
        for (size_t i = 0; i < size; ++i)
            buffer_[i].seq.store(i, std::memory_order_relaxed);
    }

    bool enqueue(const T& v) {
        size_t h = head_.load(std::memory_order_relaxed);
        while (true) {
            Cell& c = buffer_[h & mask_];
            size_t seq = c.seq.load(std::memory_order_acquire);
            intptr_t diff = (intptr_t)seq - (intptr_t)h;
            if (diff == 0) {
                if (head_.compare_exchange_weak(h, h + 1))
                {
                    c.data = v;
                    c.seq.store(h + 1, std::memory_order_release);
                    return true;
                }
            } else if (diff < 0) {
                return false; // full
            } else {
                h = head_.load(std::memory_order_relaxed);
            }
        }
    }

    bool dequeue(T& out) {
        size_t t = tail_.load(std::memory_order_relaxed);
        while (true) {
            Cell& c = buffer_[t & mask_];
            size_t seq = c.seq.load(std::memory_order_acquire);
            intptr_t diff = (intptr_t)seq - (intptr_t)(t + 1);
            if (diff == 0) {
                if (tail_.compare_exchange_weak(t, t + 1))
                {
                    out = c.data;
                    c.seq.store(t + buffer_.size(), std::memory_order_release);
                    return true;
                }
            } else if (diff < 0) {
                return false; // empty
            } else {
                t = tail_.load(std::memory_order_relaxed);
            }
        }
    }
};
```

### `MPMCQueueTests.cpp`

```cpp
#include "MPMCQueue.h"
#include <gtest/gtest.h>

TEST(MPMCQueue, EnqueueDequeue) {
    MPMCQueue<int> q(8);
    EXPECT_TRUE(q.enqueue(42));
    int x;
    EXPECT_TRUE(q.dequeue(x));
    EXPECT_EQ(x, 42);
}
```

---

# 9️⃣5️⃣ Reader‑Writer Lock (Fair, Starvation‑Free)  
**Path:** `1-src/concurrency/RWLock/`

### `RWLock.h`

```cpp
// ============================================================================
// MODULE: RWLock.h
// DOMAIN: Concurrency (Databases, Robotics Maps, Shared State)
// USE CASE:
//   - Multiple readers, single writer with fairness.
// PURPOSE:
//   - Demonstrates:
//       * Reader-writer lock
//       * Fairness (writers don't starve)
// V&V FOCUS:
//   - Stress tests
//   - Writer fairness
// PITFALLS:
//   - Reader starvation
//   - Writer starvation
// ============================================================================

#pragma once
#include <mutex>
#include <condition_variable>

class RWLock {
    std::mutex m_;
    std::condition_variable cv_;
    int readers_ = 0;
    bool writer_ = false;
    int waitingWriters_ = 0;

public:
    void lockRead() {
        std::unique_lock<std::mutex> lk(m_);
        cv_.wait(lk, [&] { return !writer_ && waitingWriters_ == 0; });
        readers_++;
    }

    void unlockRead() {
        std::lock_guard<std::mutex> lk(m_);
        readers_--;
        if (readers_ == 0)
            cv_.notify_all();
    }

    void lockWrite() {
        std::unique_lock<std::mutex> lk(m_);
        waitingWriters_++;
        cv_.wait(lk, [&] { return !writer_ && readers_ == 0; });
        waitingWriters_--;
        writer_ = true;
    }

    void unlockWrite() {
        std::lock_guard<std::mutex> lk(m_);
        writer_ = false;
        cv_.notify_all();
    }
};
```

### `RWLockTests.cpp`

```cpp
#include "RWLock.h"
#include <gtest/gtest.h>

TEST(RWLock, BasicReadWrite) {
    RWLock rw;
    rw.lockRead();
    rw.unlockRead();
    rw.lockWrite();
    rw.unlockWrite();
    SUCCEED();
}
```

---

# 9️⃣6️⃣ Safe Cancellation Token (Cooperative Thread Stop)  
**Path:** `1-src/concurrency/CancellationToken/`

### `CancellationToken.h`

```cpp
// ============================================================================
// MODULE: CancellationToken.h
// DOMAIN: Concurrency (Robotics, DAQ, Networking)
// USE CASE:
//   - Cooperative cancellation of long-running tasks.
// PURPOSE:
//   - Demonstrates:
//       * Thread-safe cancellation flag
//       * Cooperative stop pattern
// V&V FOCUS:
//   - Cancellation timing
//   - Thread exit correctness
// PITFALLS:
//   - Forceful thread termination (unsafe)
//   - Non-atomic flags
// ============================================================================

#pragma once
#include <atomic>

class CancellationToken {
    std::atomic<bool> cancel_{false};

public:
    void requestCancel() { cancel_.store(true, std::memory_order_release); }
    bool isCancelled() const { return cancel_.load(std::memory_order_acquire); }
};
```

### `CancellationTokenTests.cpp`

```cpp
#include "CancellationToken.h"
#include <gtest/gtest.h>

TEST(CancellationToken, Cancels) {
    CancellationToken t;
    EXPECT_FALSE(t.isCancelled());
    t.requestCancel();
    EXPECT_TRUE(t.isCancelled());
}
```

---

# ⭐ Batch 24 Complete  
You now have **four advanced concurrency modules**:

- Deterministic Thread Pool  
- Lock‑Free MPMC Queue  
- Fair Reader‑Writer Lock  
- Safe Cancellation Token  

These are the backbone of **high‑performance, real‑time, safety‑critical concurrency V&V**.

---

If you want, we can continue with:

### 👉 Batch 25 — Memory Safety & Sanitizer Demonstrations  
### 👉 Batch 26 — Full System Integration Examples  
### 👉 Batch 27 — Networking‑Advanced (Zero‑Copy, RDMA‑style)  

Just say **next** and we keep building.
