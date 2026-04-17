---
title: SW-SW Integration
icon: material/link
---

# :link: SW-SW Integration Tests

Eight integration suites in `2-tests/integration-sw-sw/`.

---

| Suite | Modules Integrated | Key Assertion |
|-------|--------------------|--------------|
| `watchdog_motor_test` | WatchdogTask + SafeMotorController | Expiry → motor stops, restart rejected |
| `pool_queue_test` | ThreadPool + ProducerConsumerQueue | All 1000 items delivered exactly once |
| `sensor_pipeline_test` | PressureValidator + SensorFusion | Spikes rejected before fusion; stuck detected |
| `circuit_retry_test` | RetryBackoff + CircuitBreaker | All retries fail → circuit trips OPEN |
| `gateway_test` | RateLimiter + UDPParser | Admitted → parsed; denied → not parsed; truncated → error |
| `tmr_fault_test` | TMRVoter + FaultInjector | Single fault detected, majority correct; fault cleared restores OK |
| `scheduler_deadline_test` | Scheduler + DeadlineMonitor | Fast task no miss; slow task 1 miss; 3 slow → 3 misses; reset clears |
| `robot_safety_stop_test` | ObstacleDetector + MotionQueue | BLOCKED → abort → queue empty → new enqueue rejected; WARNING → no abort |

---

## :arrows_clockwise: Data Flow Diagrams

=== "Circuit Breaker + Retry"
    ```mermaid
    sequenceDiagram
        participant C as Caller
        participant R as RetryBackoff
        participant CB as CircuitBreaker
        C->>R: call(fn)
        loop up to maxRetries
            R->>CB: recordFailure()
            CB-->>R: state == OPEN?
        end
        CB-->>C: return false (tripped)
    ```

=== "Sensor Pipeline"
    ```mermaid
    flowchart LR
        S1[Sensor A] --> V[PressureValidator]
        S2[Sensor B] --> V
        S3[Sensor C] --> V
        V -->|VALID only| F[SensorFusion]
        V -->|SPIKE/STUCK| X[❌ Rejected]
        F --> O[Fused Value]
    ```

=== "Robot Safety Stop"
    ```mermaid
    flowchart LR
        US[Ultrasound dist=0.1m] --> OD[ObstacleDetector BLOCKED]
        OD --> MQ[MotionQueue.abort]
        MQ --> E[Queue empty ✓]
        MQ --> N[New cmds rejected ✓]
    ```
