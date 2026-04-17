# ⭐ **4) ZeroCopyFrame — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Struct‑of‑arrays indexing  
- Channel/sample addressing  
- Out‑of‑bounds protection  
- Zero‑copy correctness  

---

## ✅ **TC‑ZCF‑01: Correct Element Access**

### **What is tested**
Indexing formula: `base[ch * samples + s]`.

### **Why required**
- Ensures correct mapping of multi‑channel data.  
- Prevents channel cross‑talk.

### **How tested**
- Buffer = `{1,2,3,4,5,6}`  
- channels=2, samples=3  
- at(1,2) → 6  

---

## ✅ **TC‑ZCF‑02: Out‑of‑Bounds Access Throws Exception**

### **What is tested**
Bounds checking.

### **Why required**
- Prevents memory corruption.  
- Required for safety‑critical DAQ.

### **How tested**
- Call `at(5,0)` or `at(0,10)`  
- Expect `std::runtime_error`.

---

## ⭐ Summary (ZeroCopyFrame)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑ZCF‑01 | Correct indexing | Data integrity | at(1,2)=6 |
| TC‑ZCF‑02 | Bounds checking | Safety | OOB → exception |

---
