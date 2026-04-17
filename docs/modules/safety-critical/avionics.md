---
title: Avionics
icon: material/airplane
tags: [Avionics, DO-178C, TMR]
---

# :airplane: Avionics — DO-178C

<div class="standards-row">
<span class="std-chip std-do178c">DO-178C Level A</span>
</div>

---

## :jigsaw: Modules

=== "AltitudeFromPressure"
    Barometric altitude from raw ADC pressure using the ISA standard atmosphere formula.

    | TC-ID | Input | Expected |
    |-------|-------|---------|
    | TC-AVI-AFP-01 | 101325 Pa | 0 m ± 1 m |
    | TC-AVI-AFP-02 | 89876 Pa | 1000 m ± 5 m |
    | TC-AVI-AFP-03 | 0 Pa | ERROR_RANGE |
    | TC-AVI-AFP-04 | Decreasing sweep | Altitude strictly increases |

=== "WordParser (ARINC-429)"
    Decode label, SSM, SDI, BNR data fields from a 32-bit ARINC-429 word.

    | TC-ID | Test | Pass condition |
    |-------|------|---------------|
    | TC-AVI-WP-01 | Known label 0x20 | `getLabel() == 0x20` |
    | TC-AVI-WP-02 | Odd parity valid word | `checkParity() == true` |
    | TC-AVI-WP-03 | Parity bit flipped | `checkParity() == false` |
    | TC-AVI-WP-04 | BNR word 0x00020000 | Decoded float ≈ expected ± 0.001 |

=== "Annunciator"
    Flight-mode string + alert level mapping.

    | TC-ID | Mode | Expected string | Alert |
    |-------|------|-----------------|-------|
    | TC-AVI-ANN-01 | TAKEOFF | "TO" | NORMAL |
    | TC-AVI-ANN-02 | LAND | "LAND" | CAUTION |
    | TC-AVI-ANN-03 | STALL | "STALL" | WARNING |
    | TC-AVI-ANN-04 | Unknown enum | "UNKNOWN" | ADVISORY |

=== "TMR Voter"
    Triple Modular Redundancy — majority vote with fault flag.

    | TC-ID | Inputs | Output | Result |
    |-------|--------|--------|--------|
    | TC-AVI-TMR-01 | 10, 10, 10 | 10 | OK |
    | TC-AVI-TMR-02 | 10, 10, 99 | 10 | SINGLE_FAULT ch-C |
    | TC-AVI-TMR-03 | 10, 99, 99 | 99 | DOUBLE_FAULT |
    | TC-AVI-TMR-04 | 1, 2, 3 | — | NO_MAJORITY |

---

!!! danger "DO-178C Level A Requirement"
    Every decision point in the Voter logic must be covered by MC/DC.
    **100% statement, branch, and MC/DC** coverage is non-negotiable.
