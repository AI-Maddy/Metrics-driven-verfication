---
title: Standards Map
icon: material/map-marker
---

# :world_map: Standards → Modules Map

| Standard | Domain | Required Coverage | Modules |
|----------|--------|------------------|---------|
| **ISO 26262 ASIL-D** | Automotive braking | 100% stmt+branch+MC/DC+state | `safety/BrakeController`, `SafeMotorController` |
| **ISO 26262 ASIL-B** | ADAS, CAN | 100% stmt+branch, MC/DC where compound | `automotive/ADAS/LaneDeparture`, `automotive/CAN/CANFrame` |
| **DO-178C Level A** | Avionics voter, annunciator | 100% stmt+branch+MC/DC | `avionics/TMR/Voter`, `avionics/FlightModes/Annunciator` |
| **DO-178C Level B** | Avionics altitude, ARINC | 100% stmt+branch | `avionics/ADC/AltitudeFromPressure`, `avionics/ARINC429/WordParser` |
| **IEC 62304 Class C** | Medical imaging | 100% stmt+branch, traceability | `medical/CT/ForwardProjection`, `medical/MRI/KSpaceFilter` |
| **IEC 61511 SIL-2** | O&G alarms, sensors | 100% stmt+branch, alarm independence | `oilandgas/Alarms/PressureAlarm`, `oilandgas/Sensors/PressureValidator` |
| **IEC 61508 SIL-2** | Embedded OS, fault injection | 100% stmt+branch | `embedded_os/`, `fault_injection/` |
| **IEC 61508 SIL-3** | Safety interlocks | 100% + MC/DC | `realtime/SafetyInterlock` |
| **MISRA C++ 2008** | Embedded C++ | Style + safety rules | `hardware/`, `embedded/` |
| **Internal** | Patterns, idioms, system | ≥80% | All other modules |
