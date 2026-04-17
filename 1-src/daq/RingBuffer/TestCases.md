# ⭐ **1) RingBuffer — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Lock‑free SPSC push/pop  
- Wrap‑around correctness  
- Full/empty detection  
- Deterministic ordering  
- No data corruption  

---

## ✅ **TC‑RB‑01: Push Then Pop Returns Same Value**

### **What is tested**
Basic correctness of enqueue/dequeue.

### **Why required**
- Fundamental FIFO behavior.  
- Ensures no corruption or reordering.

### **How tested**
- Push value `10`.  
- Pop into variable.  
- Assert popped value == 10.

---

## ✅ **TC‑RB‑02: Pop on Empty Returns False**

### **What is tested**
Empty detection logic.

### **Why required**
- Prevents reading uninitialized memory.  
- Ensures consumer does not misinterpret empty buffer.

### **How tested**
- Create empty buffer.  
- Call `pop(x)`.  
- Expect `false`.

---

## ✅ **TC‑RB‑03: Push Until Full → Last Push Fails**

### **What is tested**
Full‑buffer detection.

### **Why required**
- Prevents overwriting unread data.  
- Critical for real‑time DAQ integrity.

### **How tested**
- For buffer size N, push N elements.  
- The Nth push must fail (because SPSC ring uses N‑1 capacity).  
- Assert last push returns false.

---

## ✅ **TC‑RB‑04: Wrap‑Around Behavior Is Correct**

### **What is tested**
Correct modulo indexing.

### **Why required**
- Ensures ring buffer works continuously in real‑time loops.  
- Prevents index overflow or corruption.

### **How tested**
- Push until full.  
- Pop one.  
- Push another.  
- Pop all.  
- Assert FIFO order preserved.

---

## ⭐ Summary (RingBuffer)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑RB‑01 | Basic push/pop | FIFO correctness | Push 10 → pop 10 |
| TC‑RB‑02 | Empty pop | Safety | pop() returns false |
| TC‑RB‑03 | Full detection | Prevent overwrite | Push N times |
| TC‑RB‑04 | Wrap‑around | Continuous operation | Push/pop around boundary |

---
