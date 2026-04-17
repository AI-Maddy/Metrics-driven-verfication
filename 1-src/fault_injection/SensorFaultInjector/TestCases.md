# ⭐ Test Case Documentation Format (What / Why / How)

Every test case will include:

### **1. What is tested**  
The specific behavior, requirement, or failure mode.

### **2. Why this test case is required**  
The safety, correctness, or robustness justification.

### **3. How it is tested**  
The method, inputs, expected outputs, and validation logic.

---

# ⭐ Example: **SensorFaultInjector** — Full Test Case Set

Below are **8 complete test cases**, each written in a professional V&V style.

---

# ✅ **TC‑01: No Fault → Pass‑Through Behavior**

### **What is tested**
The injector must return the original sensor value when no fault is configured.

### **Why this test case is required**
- Ensures the injector does not alter data unintentionally.  
- Validates the default state (critical for safety).  
- Prevents false positives in downstream safety logic.

### **How it is tested**
- Configure injector with `SensorFaultType::NONE`.  
- Input value: `v = 42.0`, `dt = 0.1`.  
- Expected output: `42.0` exactly.  
- Compare output with input using exact float equality.

---

# ✅ **TC‑02: Stuck‑At Fault Produces Constant Output**

### **What is tested**
The injector must override all sensor values with the configured stuck‑at value.

### **Why this test case is required**
- Stuck‑at faults are common in automotive, robotics, and industrial sensors.  
- Safety logic must detect and handle this condition.  
- Ensures deterministic override behavior.

### **How it is tested**
- Configure injector: `STUCK_AT`, param = `5.0`.  
- Feed multiple varying inputs: `10`, `20`, `100`.  
- Expected output: always `5.0`.

---

# ✅ **TC‑03: Noise Fault Adds Gaussian Noise**

### **What is tested**
Noise injection must add normally distributed noise scaled by the parameter.

### **Why this test case is required**
- Noise faults simulate EMI, sensor degradation, and analog drift.  
- Ensures noise is applied deterministically (seeded RNG).  
- Validates reproducibility for test automation.

### **How it is tested**
- Configure injector: `NOISE`, param = `σ = 2.0`.  
- Input: `v = 10.0`.  
- Expected output: `10 + noise`, where noise is deterministic due to fixed seed.  
- Validate using known expected value from seeded RNG.

---

# ✅ **TC‑04: Dropout Fault Produces Zero or NaN**

### **What is tested**
Dropout fault must simulate sensor disconnection.

### **Why this test case is required**
- Dropouts occur in loose connectors, EMI, or cable faults.  
- Safety logic must detect missing data.  
- Ensures deterministic dropout behavior.

### **How it is tested**
- Configure injector: `DROPOUT`, param = `0`.  
- Input: any value.  
- Expected output: `0.0`.  
- Configure param = `1`.  
- Expected output: `NaN`.  
- Validate using `std::isnan()`.

---

# ✅ **TC‑05: Drift Fault Accumulates Over Time**

### **What is tested**
Drift fault must add a cumulative offset proportional to time.

### **Why this test case is required**
- Drift simulates thermal drift, aging, calibration loss.  
- Critical for long‑running systems (medical, industrial, robotics).  
- Ensures drift is time‑dependent and cumulative.

### **How it is tested**
- Configure injector: `DRIFT`, param = `0.5` (units per second).  
- Call `apply(v, dt)` repeatedly with `dt = 1.0`.  
- Expected outputs:  
  - Call 1: `v + 0.5`  
  - Call 2: `v + 1.0`  
  - Call 3: `v + 1.5`  

---

# ✅ **TC‑06: Drift Does Not Reset Between Calls**

### **What is tested**
Drift accumulator must persist across calls.

### **Why this test case is required**
- Ensures stateful behavior is correct.  
- Prevents incorrect resets that would hide long‑term drift.

### **How it is tested**
- Configure drift = `1.0`.  
- Call `apply(10, 0.1)` → drift = `0.1`.  
- Call `apply(10, 0.1)` → drift = `0.2`.  
- Validate cumulative behavior.

---

# ✅ **TC‑07: Switching Fault Modes Resets Behavior**

### **What is tested**
Changing fault type must reset internal state (e.g., drift accumulator).

### **Why this test case is required**
- Prevents cross‑contamination between fault modes.  
- Ensures deterministic behavior when switching faults dynamically.

### **How it is tested**
- Apply drift for several steps.  
- Switch to STUCK_AT.  
- Expected: output = stuck value, drift no longer applied.

---

# ✅ **TC‑08: Deterministic Noise Output (Seeded RNG)**

### **What is tested**
Noise must be reproducible across runs.

### **Why this test case is required**
- Deterministic tests are mandatory for CI pipelines.  
- Ensures RNG seeding is correct.  
- Prevents flaky tests.

### **How it is tested**
- Configure noise = `1.0`.  
- Call `apply(10, dt)` twice.  
- Expected outputs must match known values from seed `12345`.

---

# ⭐ Summary Table (for quick reference)

| Test Case | What is Tested | Why Needed | How Tested |
|-----------|----------------|------------|------------|
| TC‑01 | No‑fault passthrough | Ensures default safety | Compare input/output |
| TC‑02 | Stuck‑at override | Models common sensor failure | Feed varying inputs |
| TC‑03 | Noise injection | EMI / degradation simulation | Validate deterministic noise |
| TC‑04 | Dropout | Missing sensor data | Expect zero or NaN |
| TC‑05 | Drift accumulation | Long‑term drift | Repeated calls |
| TC‑06 | Drift persistence | State correctness | Validate accumulator |
| TC‑07 | Mode switching | Prevent cross‑fault contamination | Switch modes mid‑run |
| TC‑08 | Deterministic noise | CI stability | Compare to known RNG output |

---
