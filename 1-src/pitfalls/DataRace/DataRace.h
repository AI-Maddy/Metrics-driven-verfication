// ============================================================================
// MODULE: DataRace.h
// PITFALL: Data Race
// DOMAIN IMPACT:
//   - Networking: shared packet counters without locks
//   - DAQ: shared sample index
//   - Robotics: shared sensor state
//   - Automotive: shared display frame index
// DESCRIPTION:
//   - Two threads write to the same variable without synchronization.
//   - This is UNDEFINED BEHAVIOR.
// V&V FOCUS:
//   - TSAN (Thread Sanitizer)
//   - Stress tests (should reveal nondeterminism)
//   - Code review training
// ============================================================================

#pragma once
#include <thread>

class DataRace {
public:
    int value = 0; // shared without synchronization → race

    void run() {
        std::thread t1([&]{ for (int i = 0; i < 10000; ++i) value++; });
        std::thread t2([&]{ for (int i = 0; i < 10000; ++i) value++; });
        t1.join();
        t2.join();
    }
};
