// ============================================================================
// MODULE: DataRaceAdvanced.h
// SANITIZER: ThreadSanitizer (TSan)
// PITFALL: Multi-threaded data race
// DOMAIN IMPACT:
//   - Robotics: shared state in control loops
//   - Automotive: shared display buffers
//   - Avionics: shared navigation state
//   - DAQ: shared sample counters
// PURPOSE:
//   - Demonstrates a real-world race pattern.
// V&V FOCUS:
//   - TSan detection
//   - Stress tests
//   - Code review
// ============================================================================

#pragma once
#include <thread>

class DataRaceAdvanced {
public:
    int shared = 0;

    void run() {
        std::thread t1([&]{ for (int i = 0; i < 10000; ++i) shared++; });
        std::thread t2([&]{ for (int i = 0; i < 10000; ++i) shared++; });
        t1.join();
        t2.join();
    }
};
