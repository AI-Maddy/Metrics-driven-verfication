---
title: Tests
icon: material/test-tube
---

# :test_tube: Test Suites

| Suite | Location | Count | Framework |
|-------|---------|------:|-----------|
| Unit Tests | `2-tests/unit/` | ~65 targets | GoogleTest + CMake |
| SW-SW Integration | `2-tests/integration-sw-sw/` | 8 suites | GoogleTest |
| Safety Cases | `3-safety_cases/*/TestCases.md` | 4 × 4 TCs | Documentation |
| Mega-Integration | `2-tests/system/MegaIntegration-TestCases.md` | 10 TCs | Documentation |

---

## :rocket: Running Tests

=== "Unit Tests"
    ```bash
    cd 2-tests/unit
    ./run_unit_tests.sh                   # Normal
    ./run_unit_tests.sh --asan            # With AddressSanitizer
    ./run_unit_tests.sh --tsan            # With ThreadSanitizer
    ./run_unit_tests.sh --ubsan           # With UBSanitizer
    ./run_unit_tests.sh --filter "Safety" # Filter by name
    ```

=== "Integration Tests"
    ```bash
    cd 2-tests/integration-sw-sw
    ./run_integration_tests.sh
    ./run_integration_tests.sh --tsan     # Thread-safety pass
    ./run_integration_tests.sh --asan     # Memory-safety pass
    ```

=== "CMake Direct"
    ```bash
    mkdir build && cd build
    cmake ../2-tests/unit -GNinja -DCMAKE_BUILD_TYPE=Debug
    ninja && ctest --output-on-failure
    ```
