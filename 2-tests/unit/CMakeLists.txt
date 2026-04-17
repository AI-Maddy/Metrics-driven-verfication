cmake_minimum_required(VERSION 3.16)
project(UnitTests CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── GoogleTest ──────────────────────────────────────────────────────────────
find_package(GTest REQUIRED)
include(GoogleTest)

set(SRC "${CMAKE_SOURCE_DIR}/../../1-src")

# ── Helper macro ────────────────────────────────────────────────────────────
# Usage: add_unit_test(TARGET src_relative_path)
macro(add_unit_test TARGET SRC_REL)
    add_executable(${TARGET} "${SRC}/${SRC_REL}/Tests.cpp")
    target_include_directories(${TARGET} PRIVATE "${SRC}/${SRC_REL}")
    target_link_libraries(${TARGET} PRIVATE GTest::GTest GTest::Main)
    gtest_discover_tests(${TARGET})
endmacro()

# ── OOP / Modern C++ ────────────────────────────────────────────────────────
add_unit_test(test_shape_hierarchy        oop-examples/inheritance)
add_unit_test(test_file_handle            core/utils)
add_unit_test(test_move_only              modern-cpp/MoveOnly)
add_unit_test(test_raii_resource          modern-cpp/RAIIResource)
add_unit_test(test_optional_config        modern-cpp/OptionalConfig)
add_unit_test(test_variant_command        modern-cpp/VariantCommand)

# ── Idioms ──────────────────────────────────────────────────────────────────
add_unit_test(test_non_copyable           idioms/NonCopyable)
add_unit_test(test_type_erasure           idioms/TypeErasure)
add_unit_test(test_zero_cost              idioms/ZeroCost)
add_unit_test(test_pimpl                  idioms/pImpl)

# ── Patterns — Behavioral ───────────────────────────────────────────────────
add_unit_test(test_command                patterns/Command)
add_unit_test(test_observer               patterns/Observer)
add_unit_test(test_state                  patterns/State)
add_unit_test(test_strategy               patterns/Strategy)

# ── Patterns — Creational ───────────────────────────────────────────────────
add_unit_test(test_factory                patterns/creational/Factory)
add_unit_test(test_singleton              patterns/creational/Singleton)
add_unit_test(test_builder                patterns/creational/Builder)

# ── Patterns — Structural ───────────────────────────────────────────────────
add_unit_test(test_adapter                patterns/structural/Adapter)
add_unit_test(test_decorator              patterns/structural/Decorator)
add_unit_test(test_composite              patterns/structural/Composite)
add_unit_test(test_facade                 patterns/structural/Facade)

# ── Hardware / Embedded ─────────────────────────────────────────────────────
add_unit_test(test_gpio_hal               hardware/HAL)
add_unit_test(test_counter_isr            hardware/ISR)
add_unit_test(test_motor_statemachine     hardware/StateMachine)
add_unit_test(test_active_object          embedded/ActiveObject)
add_unit_test(test_embedded_gpio          embedded/HAL/GPIO)
add_unit_test(test_mmio                   embedded/Registers/MMIO)
add_unit_test(test_table_driven_fsm       embedded/StateMachines/TableDrivenFSM)

# ── Safety ──────────────────────────────────────────────────────────────────
add_unit_test(test_brake_controller       safety/BrakeController)
add_unit_test(test_range_checked_actuator safety/RangeCheckedActuator)
add_unit_test(test_safe_motor_controller  safety/SafeMotorController)
add_unit_test(test_watchdog_task          safety/WatchdogTask)

# ── Redundancy ──────────────────────────────────────────────────────────────
add_unit_test(test_dmr_calculator         redundancy/DMRCalculator)
add_unit_test(test_redundant_comm         redundancy/RedundantComm)
add_unit_test(test_sensor_fusion          redundancy/SensorFusion)
add_unit_test(test_tmr_voter              redundancy/TMRVoter)

# ── Fault-Tolerant ──────────────────────────────────────────────────────────
add_unit_test(test_circuit_breaker        fault-tolerant/CircuitBreaker)
add_unit_test(test_primary_backup         fault-tolerant/PrimaryBackup)
add_unit_test(test_retry_backoff          fault-tolerant/RetryBackoff)
add_unit_test(test_self_healing_fsm       fault-tolerant/SelfHealingFSM)

# ── Concurrency ─────────────────────────────────────────────────────────────
add_unit_test(test_cancellation_token     concurrency/CancellationToken)
add_unit_test(test_mpmc_queue             concurrency/MPMCQueue)
add_unit_test(test_rwlock                 concurrency/RWLock)
add_unit_test(test_thread_pool            concurrency/ThreadPool)

# ── System / Threading ──────────────────────────────────────────────────────
add_unit_test(test_file_descriptor        system/FileDescriptor)
add_unit_test(test_mmap_file              system/MMapFile)
add_unit_test(test_process_spawner        system/ProcessSpawner)
add_unit_test(test_shared_memory          system/SharedMemory)
add_unit_test(test_deadlock_pitfall       system/threading/DeadlockPitfall)
add_unit_test(test_producer_consumer_q    system/threading/ProducerConsumerQueue)
add_unit_test(test_reader_writer_cache    system/threading/ReaderWriterCache)
add_unit_test(test_thread_safe_counter    system/threading/ThreadSafeCounter)

# ── Realtime ────────────────────────────────────────────────────────────────
add_unit_test(test_deadline_monitor       realtime/DeadlineMonitor)
add_unit_test(test_isr_safe_counter       realtime/ISR-SafeCounter)
add_unit_test(test_jitter_measurement     realtime/JitterMeasurement)
add_unit_test(test_ring_buffer_rt         realtime/RingBuffer)
add_unit_test(test_safety_interlock       realtime/SafetyInterlock)
add_unit_test(test_scheduler_rt           realtime/Scheduler)
add_unit_test(test_watchdog_rt            realtime/Watchdog)

# ── Parallel ────────────────────────────────────────────────────────────────
add_unit_test(test_false_sharing          parallel/FalseSharing)
add_unit_test(test_matrix_multiply        parallel/MatrixMultiply)
add_unit_test(test_parallel_sum           parallel/ParallelSum)

# ── AMP / SMP ───────────────────────────────────────────────────────────────
add_unit_test(test_cross_core_signal      amp-smp/CrossCoreSignal)
add_unit_test(test_smp_shared_buffer      amp-smp/SMPSharedBuffer)
add_unit_test(test_per_core_queue         amp-smp/PerCoreQueue)

# ── Performance ─────────────────────────────────────────────────────────────
add_unit_test(test_memory_pool            performance/MemoryPool)
add_unit_test(test_cache_friendly_loop    performance/CacheFriendlyLoop)
add_unit_test(test_sbo                    performance/SmallBufferOptimization)

# ── Security ────────────────────────────────────────────────────────────────
add_unit_test(test_input_sanitizer        security/InputSanitizer)
add_unit_test(test_constant_time_compare  security/ConstantTimeCompare)
add_unit_test(test_secure_config          security/SecureConfig)
add_unit_test(test_secure_packet_parser   security/SecurePacketParser)

# ── Pitfalls (safe versions only — unsafe versions require sanitizer flags) ─
add_unit_test(test_buffer_overflow_safe   pitfalls/BufferOverflow)
add_unit_test(test_data_race_safe         pitfalls/DataRace)
