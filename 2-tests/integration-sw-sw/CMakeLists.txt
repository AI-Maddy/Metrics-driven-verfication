cmake_minimum_required(VERSION 3.16)
project(IntegrationTests_SW_SW CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)
include(GoogleTest)

set(SRC "${CMAKE_SOURCE_DIR}/../../1-src")
set(INTEG "${CMAKE_SOURCE_DIR}/../../2-integrations")

# ── Helper macro ────────────────────────────────────────────────────────────
# add_integration_test(TARGET sources... INCLUDES dirs...)
function(add_integration_test TARGET)
    cmake_parse_arguments(ARG "" "" "SOURCES;INCLUDES" ${ARGN})
    add_executable(${TARGET} ${ARG_SOURCES})
    target_include_directories(${TARGET} PRIVATE ${ARG_INCLUDES})
    target_link_libraries(${TARGET} PRIVATE GTest::GTest GTest::Main)
    gtest_discover_tests(${TARGET})
endfunction()

# ────────────────────────────────────────────────────────────────────────────
# 1. SafeMotorController + WatchdogTask
#    Tests that the watchdog triggers safe-state in the motor controller.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_watchdog_motor
    SOURCES "${CMAKE_SOURCE_DIR}/watchdog_motor_test.cpp"
    INCLUDES "${SRC}/safety" "${SRC}/realtime"
)

# ────────────────────────────────────────────────────────────────────────────
# 2. ProducerConsumerQueue + ThreadPool
#    Tests that the thread pool correctly drains a producer-consumer queue.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_pool_queue
    SOURCES "${CMAKE_SOURCE_DIR}/pool_queue_test.cpp"
    INCLUDES "${SRC}/system/threading" "${SRC}/concurrency"
)

# ────────────────────────────────────────────────────────────────────────────
# 3. SensorFusion + PressureValidator  (OilAndGas pipeline)
#    Tests that validated sensors feed into fusion correctly.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_sensor_pipeline
    SOURCES "${CMAKE_SOURCE_DIR}/sensor_pipeline_test.cpp"
    INCLUDES "${SRC}/redundancy" "${SRC}/oilandgas/Sensors"
)

# ────────────────────────────────────────────────────────────────────────────
# 4. CircuitBreaker + RetryBackoff
#    Tests that retry exhaustion trips the circuit breaker.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_circuit_retry
    SOURCES "${CMAKE_SOURCE_DIR}/circuit_retry_test.cpp"
    INCLUDES "${SRC}/fault-tolerant"
)

# ────────────────────────────────────────────────────────────────────────────
# 5. RateLimiter + UDPParser  (Networking gateway)
#    Tests that the rate limiter gates UDP packet parsing.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_gateway
    SOURCES "${CMAKE_SOURCE_DIR}/gateway_test.cpp"
    INCLUDES "${SRC}/networking"
)

# ────────────────────────────────────────────────────────────────────────────
# 6. TMRVoter + SensorFaultInjector  (Redundant sensor channel)
#    Tests fault injection into one voter channel.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_tmr_fault
    SOURCES "${CMAKE_SOURCE_DIR}/tmr_fault_test.cpp"
    INCLUDES "${SRC}/redundancy" "${SRC}/fault_injection"
)

# ────────────────────────────────────────────────────────────────────────────
# 7. DeadlineMonitor + Scheduler  (Real-time pipeline)
#    Tests that the scheduler triggers deadline violations in the monitor.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_scheduler_deadline
    SOURCES "${CMAKE_SOURCE_DIR}/scheduler_deadline_test.cpp"
    INCLUDES "${SRC}/realtime"
)

# ────────────────────────────────────────────────────────────────────────────
# 8. ObstacleDetector + MotionQueue  (Robotics safety stop)
#    Tests that BLOCKED obstacle status aborts the motion queue.
# ────────────────────────────────────────────────────────────────────────────
add_integration_test(integ_robot_safety_stop
    SOURCES "${CMAKE_SOURCE_DIR}/robot_safety_stop_test.cpp"
    INCLUDES "${SRC}/robotics/Perception" "${SRC}/robotics/Motion"
)
