---
title: Use Cases
icon: material/factory
tags: [Use Cases, Domains]
---

# :factory: Domain Use Cases

---

## :car: Automotive

!!! example "Automotive Display + Safety Monitor"
    **Scenario**: Instrument cluster receives CAN frames, filters speed, detects lane departure, triggers DTC.

    **Modules involved**: `CANFrame` → `SpeedFilter` → `LaneDeparture` → `DTCStore`

    **Safety goal**: Never display false SAFE when vehicle is departing lane (ASIL-B)

---

## :airplane: Avionics

!!! example "Sensor Voting + Mode Annunciation"
    **Scenario**: Three redundant pressure sensors voted by TMR, altitude computed, flight mode annunciated.

    **Modules involved**: `AltitudeFromPressure` × 3 → `Voter` → `Annunciator`

    **Standard**: DO-178C Level A — 100% MC/DC on voter logic

---

## :hospital: Medical Imaging

!!! example "MRI K-Space → Image Reconstruction"
    **Scenario**: Raw k-space data filtered, envelope detected, forward-projected for CT, DICOM metadata validated.

    **Modules involved**: `KSpaceFilter` → `EnvelopeDetector` → `ForwardProjection` → `DICOM/Metadata`

    **Standard**: IEC 62304 Class C — full numerical accuracy tests

---

## :robot: Robotics

!!! example "Obstacle-Aware Navigation"
    **Scenario**: Obstacle detected via ultrasound → motion queue aborted → replanner triggered.

    **Modules involved**: `ObstacleDetector` → `MotionQueue` → `ComplementaryFilter` → `DifferentialDrive`

---

## :oil_drum: Oil & Gas

!!! example "Process Control Loop"
    **Scenario**: Pressure sensor validated → PID controller → flow counter → alarm if overrange.

    **Modules involved**: `PressureValidator` → `PID` → `FlowCounter` → `PressureAlarm`

    **Standard**: IEC 61511 SIL-2 — alarm independence verified

---

## :satellite: Advanced Networking

!!! example "Zero-Copy Packet Pipeline"
    **Scenario**: NIC ring buffer → zero-copy packet → RDMA → rate limiter → UDP parser.

    **Modules involved**: `NICRxRing` → `ZeroCopyPacket` → `RDMAMemory` → `RateLimiter` → `UDPParser`

---

## :chart_with_upwards_trend: Mega-Integration

!!! example "Cross-Domain Safety System"
    **Scenario**: All 10 integration modules exercised together — sensor fusion feeds automotive + robotics;
    networking delivers commands; fault injection stresses the redundancy layer.

    [View Mega-Integration Test Cases →](../tests/mega-integration.md)
