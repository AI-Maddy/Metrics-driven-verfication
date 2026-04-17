# ⭐ **2) TimestampCorrector — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Monotonic timestamp enforcement  
- Backward timestamp clamping  
- State persistence  

---

## ✅ **TC‑TS‑01: Increasing Timestamps Pass Through**

### **What is tested**
Normal monotonic timestamps must not be modified.

### **Why required**
- Ensures no unnecessary correction.  
- Baseline correctness.

### **How tested**
- Call `correct(100)` → expect 100  
- Call `correct(150)` → expect 150  

---

## ✅ **TC‑TS‑02: Backward Timestamp Is Clamped**

### **What is tested**
Backward jumps must be corrected to last known timestamp.

### **Why required**
- Prevents negative time deltas in DAQ pipelines.  
- Protects downstream DSP algorithms.

### **How tested**
- correct(100) → 100  
- correct(90) → 100  

---

## ⭐ Summary (TimestampCorrector)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑TS‑01 | Monotonic pass‑through | Baseline correctness | 100 → 150 |
| TC‑TS‑02 | Backward clamp | Prevent negative deltas | 100 then 90 → 100 |

---
