# ⭐ **1) CooperativeScheduler — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Deterministic task ordering  
- Cooperative execution (no preemption)  
- Task registration  
- Single‑cycle execution semantics  

---

## ✅ **TC‑SCHD‑01: Tasks Execute in Registration Order**

### **What is tested**
The scheduler must run tasks in the exact order they were added.

### **Why required**
- Cooperative schedulers rely on strict ordering.  
- Prevents nondeterministic behavior in embedded loops.  
- Required for predictable timing.

### **How tested**
- Add two tasks:  
  - Task A sets `x = 1`  
  - Task B sets `x = 2`  
- Call `runOnce()`.  
- Expected final value: `x == 2`.

---

## ✅ **TC‑SCHD‑02: Multiple Calls to runOnce Execute Tasks Repeatedly**

### **What is tested**
Scheduler must not clear tasks after execution.

### **Why required**
- Embedded loops run continuously.  
- Ensures persistent task list.

### **How tested**
- Add task that increments counter.  
- Call `runOnce()` twice.  
- Expected counter = 2.

---

## ⭐ Summary (CooperativeScheduler)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑SCHD‑01 | Task order | Determinism | A then B |
| TC‑SCHD‑02 | Persistence | Embedded loop correctness | runOnce twice |

---
