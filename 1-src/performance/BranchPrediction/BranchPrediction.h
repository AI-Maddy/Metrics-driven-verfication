// ============================================================================
// MODULE: BranchPrediction.h
// PERFORMANCE TOPIC: Branch Prediction, Hot/Cold Paths
// DOMAIN IMPACT:
//   - Networking: packet classification
//   - Robotics: obstacle checks
//   - Automotive: ADAS decision trees
// DESCRIPTION:
//   - Demonstrates structuring code to favor predictable branches.
// V&V FOCUS:
//   - Profiling branch mispredicts
//   - Hot path correctness
// PITFALLS:
//   - Highly unpredictable branches → performance cliff
// ============================================================================

#pragma once
#include <vector>

class BranchPrediction {
public:
    static int countPositives(const std::vector<int>& v) {
        int c = 0;
        for (int x : v) {
            // Hot path: most values are positive
            if (x > 0)
                c++;
        }
        return c;
    }
};
