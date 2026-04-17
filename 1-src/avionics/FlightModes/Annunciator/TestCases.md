# Annunciator — Test Cases

## What is tested
Flight-mode annunciator: maps active flight mode to the correct display string and alert level.

## Why required
Incorrect mode annunciation misleads pilots; display-output coverage is required by DO-178C.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AVI-ANN-01 | TAKEOFF mode → string "TO" and NORMAL alert | Nominal mapping | Assert `annunciate(TAKEOFF) == {"TO", NORMAL}` |
| TC-AVI-ANN-02 | LAND mode → string "LAND" and CAUTION alert | Caution mapping | Assert `annunciate(LAND) == {"LAND", CAUTION}` |
| TC-AVI-ANN-03 | STALL mode → string "STALL" and WARNING alert | Warning path | Assert `annunciate(STALL) == {"STALL", WARNING}` |
| TC-AVI-ANN-04 | Unknown mode enum value → UNKNOWN / ADVISORY | Robustness | Pass `static_cast<FlightMode>(99)`; assert graceful default |
