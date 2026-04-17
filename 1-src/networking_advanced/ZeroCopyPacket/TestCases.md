# ⭐ **1) ZeroCopyPacket — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Scatter‑gather segment indexing  
- Cross‑segment access  
- Out‑of‑bounds detection  
- Zero‑copy semantics (no copying of data)  

---

## ✅ **TC‑ZCP‑01: Single Segment Access Works**

### **What is tested**
Basic indexing within a single segment.

### **Why required**
- Ensures the simplest case works correctly.  
- Validates offset logic before multi‑segment complexity.

### **How tested**
- Add segment `{1,2,3}`.  
- Call `at(0)`, `at(1)`, `at(2)`.  
- Assert values match.

---

## ✅ **TC‑ZCP‑02: Multi‑Segment Access Works Across Boundaries**

### **What is tested**
Correct offset accumulation across segments.

### **Why required**
- Scatter‑gather I/O depends on correct cross‑segment indexing.  
- Prevents subtle bugs in zero‑copy pipelines.

### **How tested**
- Segment A: `{1,2}`  
- Segment B: `{3,4}`  
- `at(3)` should return `4`.  
- Assert correctness.

---

## ✅ **TC‑ZCP‑03: Out‑of‑Bounds Access Throws Exception**

### **What is tested**
Bounds checking.

### **Why required**
- Prevents memory corruption.  
- Required for safety‑critical networking.

### **How tested**
- Add segment of length 2.  
- Call `at(5)`.  
- Expect `std::runtime_error`.

---

## ⭐ Summary (ZeroCopyPacket)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑ZCP‑01 | Single‑segment access | Baseline correctness | at(0..2) |
| TC‑ZCP‑02 | Cross‑segment access | Zero‑copy integrity | at(3)=4 |
| TC‑ZCP‑03 | OOB exception | Safety | at(5) throws |

---
