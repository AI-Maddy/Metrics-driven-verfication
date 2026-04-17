# ⭐ **3) RMS (Sliding Window RMS Calculator)**

## System Behaviors Under Test

- Sliding window update  
- Removal of old samples  
- Correct RMS math  
- Boundary behavior  

---

## ✅ **TC‑RMS‑01: Constant Signal Produces Constant RMS**

### **What is tested**
RMS of constant input must equal the constant.

### **Why required**
- Baseline DSP correctness.  
- Ensures no drift or accumulation error.

### **How tested**
- Window size = 4  
- Feed four samples of value 2  
- RMS = 2  

---

## ✅ **TC‑RMS‑02: Sliding Window Removes Old Samples**

### **What is tested**
Old samples must be subtracted correctly.

### **Why required**
- Prevents memory leak in sum of squares.  
- Ensures correct sliding behavior.

### **How tested**
- Window size = 2  
- Feed: 2 → 4  
- RMS = sqrt((2² + 4²)/2) = sqrt(10)  
- Feed: 6  
- RMS = sqrt((4² + 6²)/2) = sqrt(26)  

---

## ⭐ Summary (RMS)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑RMS‑01 | Constant RMS | DSP correctness | 2,2,2,2 → RMS=2 |
| TC‑RMS‑02 | Sliding window | Correct removal | 2,4,6 sequence |

---
