# ObstacleDetector — Test Cases

## What is tested
Obstacle detection from range sensor: classify as FREE / WARNING / BLOCKED based on distance.

## Why required
Missed obstacle detection is a safety hazard; every classification threshold must be tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-ROB-OD-01 | Distance > safe threshold → FREE | Nominal | 2.0 m (threshold 1.0 m); assert FREE |
| TC-ROB-OD-02 | Distance in warning zone → WARNING | Alert | 0.5 m (warning = 0.8 m); assert WARNING |
| TC-ROB-OD-03 | Distance ≤ stop threshold → BLOCKED | Emergency | 0.1 m; assert BLOCKED |
| TC-ROB-OD-04 | Sensor returns max range (no echo) → FREE | Edge case | Max range value; assert FREE |
