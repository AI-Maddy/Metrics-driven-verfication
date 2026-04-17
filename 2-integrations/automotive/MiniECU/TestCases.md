### Context: `MiniECU`

Key behaviors:

- **`processCAN(raw, dt)`**  
  - Decodes a CAN frame  
  - If `id == 0x100` and `dlc >= 2`, computes wheel speed and filters it  
  - On decode error → logs DTC `0x0001`

- **`validatePedal(p1, p2)`**  
  - Uses `SafetyInterlock` to compare redundant pedal sensors  
  - On mismatch → logs DTC `0x0002`

---

## TC‑ECU‑01: Valid Wheel Speed Frame Updates Speed

**What is tested**  
Correct handling of a valid wheel‑speed CAN frame: decoding, filtering, and state update.

**Why this test case is required**

- This is the **primary functional path** of the ECU.  
- Ensures that, under nominal conditions, the ECU produces a meaningful speed value.  
- Any regression here breaks almost all higher‑level behavior (cruise control, ABS, etc.).

**How it is tested**

- Construct a valid raw CAN frame with:
  - `id = 0x100`
  - `dlc >= 2`
  - `data[0] = 50`, `data[1] = 10` → speed = `50 + 10 * 0.1 = 51.0`
- Call `processCAN(raw, dt = 0.1f)`.  
- Read `ecu.speed()`.  
- **Expected:** `speed()` is close to `51.0` after filtering (or exactly 51.0 if filter is pass‑through on first sample).  
- Assert with `EXPECT_NEAR`.

---

## TC‑ECU‑02: Non‑Wheel‑Speed Frame Does Not Change Speed

**What is tested**  
Frames with other IDs must not affect the wheel speed state.

**Why this test case is required**

- Prevents **cross‑talk** between unrelated CAN messages.  
- Ensures ID‑based routing is correct.  
- Critical when multiple signals share the same bus.

**How it is tested**

- Initialize ECU and set a known speed by first sending a valid `0x100` frame.  
- Then send a frame with:
  - `id = 0x200` (non‑wheel‑speed)  
  - Valid `dlc`, arbitrary data.  
- Call `processCAN` with this second frame.  
- **Expected:** `speed()` remains unchanged.  
- Assert that `speed()` before and after the second frame are equal.

---

## TC‑ECU‑03: Short DLC Frame Is Ignored (No Speed Update)

**What is tested**  
Frames with `dlc < 2` must not be used to compute wheel speed.

**Why this test case is required**

- Protects against malformed or truncated frames.  
- Prevents reading uninitialized or invalid data bytes.  
- This is a **robustness and safety** requirement.

**How it is tested**

- Send a frame with:
  - `id = 0x100`  
  - `dlc = 1`  
  - Some data in `data[0]`.  
- Before sending, set speed via a valid frame.  
- Call `processCAN` with the short DLC frame.  
- **Expected:** `speed()` remains unchanged.  
- Assert equality of speed before/after.

---

## TC‑ECU‑04: CAN Decode Error Logs DTC 0x0001

**What is tested**  
On any exception during CAN decode, the ECU must log DTC `0x0001`.

**Why this test case is required**

- Ensures **fault visibility** for communication issues.  
- Required for diagnostics and safety standards (e.g., ISO 26262).  
- Confirms that exceptions are not silently swallowed.

**How it is tested**

- Provide a deliberately malformed raw buffer that will cause `CANCodec::decode` to throw (e.g., invalid length or pattern, depending on implementation).  
- Call `processCAN(raw, dt)`.  
- After the call, inspect `ecu.dtcs()`.  
- **Expected:** `dtcs()` contains `0x0001`.  
- Assert `dtcs().size() == 1` and `dtcs()[0] == 0x0001`.

---

## TC‑ECU‑05: Pedal Mismatch Logs DTC 0x0002

**What is tested**  
Redundant pedal sensors that disagree beyond tolerance must trigger DTC `0x0002`.

**Why this test case is required**

- Redundant pedal sensing is a **core safety mechanism** (unintended acceleration, etc.).  
- Ensures `SafetyInterlock` is wired correctly into diagnostics.  
- Required for safety goal coverage (e.g., “no unintended torque request”).

**How it is tested**

- Call `validatePedal(p1 = 0.1f, p2 = 0.5f)` with a difference larger than the configured tolerance (`0.05f`).  
- After the call, inspect `ecu.dtcs()`.  
- **Expected:** `dtcs()` contains `0x0002`.  
- Assert `dtcs().size() == 1` and `dtcs()[0] == 0x0002`.

---

## TC‑ECU‑06: Pedal Match Does Not Log DTC

**What is tested**  
When redundant pedal sensors agree within tolerance, no DTC must be logged.

**Why this test case is required**

- Prevents **false positives** that could disable the vehicle unnecessarily.  
- Ensures tolerance logic is correct and not overly strict.

**How it is tested**

- Call `validatePedal(p1 = 0.10f, p2 = 0.12f)` (difference `0.02f < 0.05f`).  
- Inspect `ecu.dtcs()`.  
- **Expected:** `dtcs().empty() == true`.  
- Assert `dtcs().size() == 0`.

---

## TC‑ECU‑07: Multiple Faults Accumulate DTCs

**What is tested**  
The DTC store must accumulate multiple distinct faults.

**Why this test case is required**

- Real ECUs often log multiple simultaneous issues.  
- Ensures DTC storage is not overwritten or cleared unintentionally.  
- Important for post‑incident analysis.

**How it is tested**

- First, trigger a CAN decode error → expect `0x0001`.  
- Then, trigger a pedal mismatch → expect `0x0002`.  
- Inspect `ecu.dtcs()`.  
- **Expected:** size ≥ 2 and contains both `0x0001` and `0x0002`.  
- Assert presence of both codes.

---

## TC‑ECU‑08: Speed Filter Is Actually Applied Over Time

**What is tested**  
`SpeedFilter` is not bypassed; speed evolves according to filter behavior.

**Why this test case is required**

- Filtering is critical for stability (no oscillations, no jitter).  
- Ensures integration between `MiniECU` and `SpeedFilter` is correct.  
- Validates dynamic behavior, not just a single sample.

**How it is tested**

- Send a sequence of wheel‑speed frames with a step change (e.g., from 0 to 100).  
- Call `processCAN` repeatedly with `dt` steps.  
- Observe `speed()` over time.  
- **Expected:** speed approaches the new value smoothly (depending on filter design), not instant jump if filter is low‑pass.  
- Assert monotonic approach or expected intermediate values based on filter spec.

---

### Quick Summary Table

| ID        | What is tested                                | Why required                                      | How it’s tested (short)                          |
|-----------|-----------------------------------------------|---------------------------------------------------|--------------------------------------------------|
| TC‑ECU‑01 | Valid wheel‑speed frame updates speed         | Core functional path                              | Valid `0x100` frame → check `speed()`            |
| TC‑ECU‑02 | Non‑wheel‑speed frame ignored                 | Prevent cross‑talk                                | `id != 0x100` → `speed()` unchanged              |
| TC‑ECU‑03 | Short DLC ignored                             | Robustness to malformed frames                    | `dlc < 2` → `speed()` unchanged                  |
| TC‑ECU‑04 | Decode error logs DTC `0x0001`                | Fault visibility for comm errors                  | Force decode exception → check DTC list          |
| TC‑ECU‑05 | Pedal mismatch logs DTC `0x0002`              | Safety for redundant pedal sensors                | Large mismatch → DTC `0x0002`                    |
| TC‑ECU‑06 | Pedal match does not log DTC                  | Avoid false positives                              | Small difference → no DTC                        |
| TC‑ECU‑07 | Multiple faults accumulate DTCs               | Realistic multi‑fault diagnostics                 | Trigger both faults → both codes present         |
| TC‑ECU‑08 | Speed filter dynamic behavior is exercised    | Validate integration with filter, not bypassed    | Step input sequence → observe filtered response  |

---

If you tell me **“continue for NavStack”**, **“continue for ControlLoop”**, or **“continue for all integration modules”**, I’ll do the same style for those next.
Perfect, Madhavan — since you said **“next”** in the context of *continuing detailed test‑case documentation*, I will now generate the next full set of professional‑grade test cases.

We already completed:

- **SensorFaultInjector**  
- **MiniECU**

So the next logical integration module is:
