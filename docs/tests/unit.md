---
title: Unit Tests
icon: material/microscope
---

# :microscope: Unit Tests

`2-tests/unit/CMakeLists.txt` contains ~65 GoogleTest targets.

---

## :package: Test Targets by Domain

=== "OOP / Modern C++"
    | Target | Module |
    |--------|--------|
    | `test_shape_hierarchy` | `oop-examples/inheritance` |
    | `test_file_handle` | `core/utils` |
    | `test_move_only` | `modern-cpp/MoveOnly` |
    | `test_raii_resource` | `modern-cpp/RAIIResource` |
    | `test_optional_config` | `modern-cpp/OptionalConfig` |
    | `test_variant_command` | `modern-cpp/VariantCommand` |

=== "Safety"
    | Target | Module |
    |--------|--------|
    | `test_brake_controller` | `safety/BrakeController` |
    | `test_range_checked_actuator` | `safety/RangeCheckedActuator` |
    | `test_safe_motor_controller` | `safety/SafeMotorController` |
    | `test_watchdog_task` | `safety/WatchdogTask` |

=== "Concurrency"
    | Target | Module |
    |--------|--------|
    | `test_cancellation_token` | `concurrency/CancellationToken` |
    | `test_mpmc_queue` | `concurrency/MPMCQueue` |
    | `test_rwlock` | `concurrency/RWLock` |
    | `test_thread_pool` | `concurrency/ThreadPool` |

=== "Patterns"
    | Target | Module |
    |--------|--------|
    | `test_factory` | `patterns/creational/Factory` |
    | `test_singleton` | `patterns/creational/Singleton` |
    | `test_builder` | `patterns/creational/Builder` |
    | `test_adapter` | `patterns/structural/Adapter` |
    | `test_decorator` | `patterns/structural/Decorator` |
    | `test_composite` | `patterns/structural/Composite` |
    | `test_facade` | `patterns/structural/Facade` |
