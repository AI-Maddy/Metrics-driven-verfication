# ⭐ **NavStack (Avionics Navigation Stack)**  
Modules involved:

- `AltitudeFromPressure`
- `ARINC429Parser`
- `TMRVoter`
- `FlightModeAnnunciator`

This is a rich avionics subsystem with redundancy, parsing, safety logic, and state machines — perfect for deep V&V.

Below is the complete, industry‑grade test‑case documentation.

---

# ⭐ **NavStack — Detailed Test‑Case Documentation**

## Overview of Behaviors Under Test

1. **Redundant pressure sensor voting**  
   - TMR median voter  
   - Fault masking  
   - Altitude computation

2. **ARINC‑429 word parsing**  
   - Label extraction  
   - SDI extraction  
   - Data field extraction  
   - SSM extraction  
   - Parity checking

3. **Flight mode annunciator**  
   - OFF → STBY → CMD transitions  
   - Fail‑safe override  
   - Illegal transitions

---

# ✅ **TC‑NAV‑01: TMR Voter Masks Single Fault**

### **What is tested**
The TMR voter must return the median of three pressure readings, masking one faulty sensor.

### **Why this test case is required**
- Redundancy is a core avionics safety mechanism.  
- Ensures a single sensor failure does not corrupt altitude.  
- Required for DAL‑B/D safety goals.

### **How it is tested**
- Inputs: `p1 = 1000`, `p2 = 1000`, `p3 = 500` (faulty).  
- Expected median = `1000`.  
- Compute altitude using `computeAltitude`.  
- Compare with altitude computed from three good sensors.

---

# ✅ **TC‑NAV‑02: All Sensors Agree → Correct Altitude**

### **What is tested**
Nominal case: all sensors provide the same pressure.

### **Why this test case is required**
- Baseline correctness.  
- Ensures no unintended bias or transformation.  
- Validates ISA altitude formula integration.

### **How it is tested**
- Inputs: `p1 = p2 = p3 = 1013.25`.  
- Expected altitude ≈ `0`.  
- Assert `EXPECT_NEAR(alt, 0.0, tolerance)`.

---

# ✅ **TC‑NAV‑03: Two Sensors Faulty → Voter Still Returns Median**

### **What is tested**
Median voter behavior when two sensors are wrong but in opposite directions.

### **Why this test case is required**
- Ensures voter does not assume “majority correctness” but strictly uses median.  
- Prevents catastrophic altitude errors.

### **How it is tested**
- Inputs: `p1 = 1000`, `p2 = 2000`, `p3 = 3000`.  
- Median = `2000`.  
- Compute altitude from 2000.  
- Assert correctness.

---

# ✅ **TC‑NAV‑04: ARINC Parser Extracts Label Correctly**

### **What is tested**
Correct extraction of the 8‑bit label field.

### **Why this test case is required**
- Label determines meaning of the ARINC word.  
- Mis‑parsed labels → wrong subsystem behavior.

### **How it is tested**
- Construct word with label = `0xAA`.  
- Parse using `parseWord`.  
- Assert `out.label == 0xAA`.

---

# ✅ **TC‑NAV‑05: ARINC Parser Extracts SDI Correctly**

### **What is tested**
Correct extraction of the 2‑bit SDI field.

### **Why this test case is required**
- SDI selects data source (e.g., left/right ADC).  
- Incorrect SDI → wrong data routing.

### **How it is tested**
- Construct word with SDI bits set to `01`.  
- Parse.  
- Assert `out.sdi == 1`.

---

# ✅ **TC‑NAV‑06: ARINC Parser Extracts Data Field Correctly**

### **What is tested**
Correct extraction of the 19‑bit data field.

### **Why this test case is required**
- Data field carries the actual measurement.  
- Incorrect extraction → corrupted navigation data.

### **How it is tested**
- Construct word with known data pattern (e.g., `0x12345`).  
- Parse.  
- Assert `out.data == 0x12345`.

---

# ✅ **TC‑NAV‑07: ARINC Parity Check Detects Error**

### **What is tested**
Odd parity validation.

### **Why this test case is required**
- ARINC‑429 requires odd parity.  
- Parity errors indicate bus corruption.  
- Safety‑critical for DAL‑A/B systems.

### **How it is tested**
- Construct word with incorrect parity bit.  
- Parse.  
- Assert `out.parityOk == false`.

---

# ✅ **TC‑NAV‑08: Flight Mode OFF → STBY → CMD Works**

### **What is tested**
Nominal flight mode transition sequence.

### **Why this test case is required**
- Ensures autopilot engagement follows correct sequence.  
- Prevents illegal direct transitions (e.g., OFF → CMD).

### **How it is tested**
- Call `engage()`.  
- Internally: `toStandby()` then `toCommand()`.  
- Assert `mode() == CMD`.

---

# ✅ **TC‑NAV‑09: Illegal Transition Throws Exception**

### **What is tested**
FSM must reject invalid transitions.

### **Why this test case is required**
- Prevents unsafe autopilot states.  
- Ensures strict DO‑178C‑style FSM behavior.

### **How it is tested**
- Create FSM.  
- Call `toCommand()` directly from OFF.  
- Expect `std::runtime_error`.

---

# ✅ **TC‑NAV‑10: Fail Mode Overrides All States**

### **What is tested**
Calling `fail()` must force the FSM into FAIL regardless of current state.

### **Why this test case is required**
- Fail‑safe override is mandatory in avionics.  
- Ensures system enters safe state under fault.

### **How it is tested**
- Transition to STBY or CMD.  
- Call `fail()`.  
- Assert `mode() == FAIL`.

---

# ⭐ Summary Table

| ID | What is tested | Why required | How tested |
|----|----------------|--------------|------------|
| TC‑NAV‑01 | Single‑fault masking | Redundancy safety | Median voter |
| TC‑NAV‑02 | Nominal altitude | Baseline correctness | ISA formula |
| TC‑NAV‑03 | Two faults | Median correctness | Extreme values |
| TC‑NAV‑04 | Label parsing | Correct routing | Bit extraction |
| TC‑NAV‑05 | SDI parsing | Source selection | Bit extraction |
| TC‑NAV‑06 | Data parsing | Measurement integrity | Known pattern |
| TC‑NAV‑07 | Parity check | Bus integrity | Wrong parity |
| TC‑NAV‑08 | Normal FSM flow | Autopilot engagement | OFF→STBY→CMD |
| TC‑NAV‑09 | Illegal transitions | Safety | Expect exception |
| TC‑NAV‑10 | Fail override | Fail‑safe behavior | Force FAIL |

---
