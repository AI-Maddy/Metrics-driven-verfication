---
title: Automotive
icon: material/car
tags: [Automotive, ISO26262, ASIL]
---

# :car: Automotive — ISO 26262

<div class="standards-row">
<span class="std-chip std-iso26262">ISO 26262</span>
</div>

---

## :jigsaw: Modules

=== "LaneDeparture"
    **Path**: `1-src/automotive/ADAS/LaneDeparture/`
    **ASIL**: B — MC/DC required on offset × speed condition

    ```cpp
    enum class LDStatus { SAFE, WARNING, CRITICAL, INVALID };
    LDStatus detect(float lateralOffsetM, float speedKmh);
    ```

    | TC-ID | Offset | Speed | Expected |
    |-------|--------|-------|---------|
    | TC-AUT-LD-01 | ±0.2 m | any | SAFE |
    | TC-AUT-LD-02 | 0.4 m | any | WARNING |
    | TC-AUT-LD-03 | 0.6 m | any | CRITICAL |
    | TC-AUT-LD-04 | NaN | any | INVALID |
    | TC-AUT-LD-05 | 0.35 m | 15 km/h | MC/DC: speed ≤ 20 keeps SAFE |

=== "CANFrame"
    **Path**: `1-src/automotive/CAN/CANFrame/`
    **Standard**: ISO 11898

    ```cpp
    struct CANFrame { uint32_t id; uint8_t dlc; uint8_t data[8]; };
    bool encode(const CANFrame&, uint8_t* buf, size_t len);
    bool decode(const uint8_t* buf, size_t len, CANFrame&);
    ```

    Test matrix covers all 16 DLC values, 11-bit ID boundary, CRC bit flip.

=== "DTCStore"
    **Path**: `1-src/automotive/Diagnostics/DTCStore/`
    **Standard**: OBD-II / ISO 15031

    | TC-ID | Operation | Expectation |
    |-------|-----------|-------------|
    | TC-AUT-DTC-01 | set × 3 | counter == 3 |
    | TC-AUT-DTC-02 | set then clear | isPresent == false |
    | TC-AUT-DTC-03 | set A+B, clear A | getAll returns {B} |
    | TC-AUT-DTC-04 | fill + 1 | ERR_FULL |

=== "SpeedFilter"
    **Path**: `1-src/automotive/Speed/SpeedFilter/`

    Low-pass filter — spike rejection test: 100→200 km/h step must not exceed 70 km/h peak output.

=== "MiniECU (Integration)"
    **Path**: `2-integrations/automotive/MiniECU/`

    Full ECU integration: CAN → decode → filter → lane check → DTC store.
    [View TestCases →](../../tests/integration-sw-sw.md)

---

!!! asil "ASIL-B Obligation"
    MC/DC coverage is **mandatory** for all compound Boolean conditions in this domain.
    The condition `(offset > warn_threshold) && (speed > 20)` requires 4 independent test vectors.
