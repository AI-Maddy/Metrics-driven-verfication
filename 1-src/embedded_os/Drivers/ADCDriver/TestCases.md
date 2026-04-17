# ⭐ **3) ADCDriver — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- ISR callback registration  
- ISR invocation correctness  
- Deterministic sample delivery  

---

## ✅ **TC‑ADC‑01: ISR Is Called With Sample Value**

### **What is tested**
Driver must invoke ISR callback with the sampled value.

### **Why required**
- Ensures correct interrupt‑driven behavior.  
- Required for sensor sampling loops.

### **How tested**
- Register ISR that stores last value.  
- Call `simulateSample(42)`.  
- Expect stored value = 42.

---

## ✅ **TC‑ADC‑02: No ISR Registered → No Crash**

### **What is tested**
Driver must safely handle missing ISR.

### **Why required**
- Prevents null‑function dereference.  
- Ensures safe startup behavior.

### **How tested**
- Do not register ISR.  
- Call `simulateSample(10)`.  
- Expect no crash.

---

## ⭐ Summary (ADCDriver)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑ADC‑01 | ISR invocation | Driver correctness | simulateSample |
| TC‑ADC‑02 | Missing ISR | Safety | no callback |

---
