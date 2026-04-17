---
title: Robotics
icon: material/robot
tags: [Robotics, Kinematics]
---

# :robot: Robotics

---

## :jigsaw: Modules

| Module | Path | Key Test |
|--------|------|---------|
| `DifferentialDrive` | `robotics/Kinematics/DifferentialDrive` | Straight-line ω≈0, 90° turn accuracy |
| `MotionQueue` | `robotics/Motion/MotionQueue` | FIFO, abort clears queue |
| `ObstacleDetector` | `robotics/Perception/ObstacleDetector` | FREE/WARNING/BLOCKED thresholds |
| `ComplementaryFilter` | `robotics/SensorFusion/ComplementaryFilter` | Static convergence, no drift |
| `ControlLoop` | `2-integrations/robotics/ControlLoop` | Integration: detect → abort → replan |

---

## :zap: Integration: Safety Stop

```mermaid
flowchart LR
    A[ObstacleDetector<br/>dist=0.1m → BLOCKED] --> B[MotionQueue.abort]
    B --> C[Queue empty ✓]
    B --> D[New enqueue rejected ✓]
```

[View SW-SW Integration Tests →](../../tests/integration-sw-sw.md)
