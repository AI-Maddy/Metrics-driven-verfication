# ⭐ **2) TimingFaultInjector — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Jitter injection  
- Overrun simulation  
- Freeze behavior  
- Deterministic timing perturbation  

---

## ✅ **TC‑TFI‑01: No Fault → dt Passes Through**

### **What is tested**
Baseline timing behavior.

### **Why required**
- Ensures no unintended timing distortion.  
- Required for deterministic real‑time loops.

### **How tested**
- Set NONE.  
- Input dt = 0.1.  
- Output must be 0.1.

---

## ✅ **TC‑TFI‑02: Jitter Adds Gaussian Noise**

### **What is tested**
JITTER mode must add deterministic noise (seeded RNG).

### **Why required**
- Models clock instability, scheduling jitter.  
- Ensures reproducible test results.

### **How tested**
- Set JITTER, param = 0.01.  
- Input dt = 1.0.  
- Expected output = `1.0 + jitter_value_from_seed`.

---

## ✅ **TC‑TFI‑03: Overrun Adds Fixed Delay**

### **What is tested**
OVERRUN mode must add a fixed time offset.

### **Why required**
- Models long‑running tasks.  
- Ensures watchdog logic can be tested.

### **How tested**
- Set OVERRUN, param = 0.5.  
- Input dt = 1.0.  
- Expected output = 1.5.

---

## ✅ **TC‑TFI‑04: Freeze Returns Zero dt**

### **What is tested**
FREEZE mode must stop time progression.

### **Why required**
- Models deadlocks, hangs, or clock failures.  
- Required for safety‑critical timing analysis.

### **How tested**
- Set FREEZE.  
- Input dt = 0.1.  
- Expected output = 0.0.

---

## ⭐ Summary (TimingFaultInjector)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑TFI‑01 | Pass‑through | Baseline | dt unchanged |
| TC‑TFI‑02 | Jitter | Clock instability | dt + noise |
| TC‑TFI‑03 | Overrun | Watchdog testing | dt + param |
| TC‑TFI‑04 | Freeze | Deadlock simulation | dt = 0 |

---
