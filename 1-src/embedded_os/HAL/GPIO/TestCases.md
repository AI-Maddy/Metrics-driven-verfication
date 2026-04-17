# ⭐ **2) GPIO HAL — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Pin write/read correctness  
- Default pin state  
- Isolation between pins  

---

## ✅ **TC‑GPIO‑01: Write Then Read Returns Same Value**

### **What is tested**
Basic GPIO functionality.

### **Why required**
- HAL correctness is foundational for all drivers.  
- Prevents incorrect hardware abstraction.

### **How tested**
- Write pin 5 = true.  
- Read pin 5.  
- Expect true.

---

## ✅ **TC‑GPIO‑02: Unwritten Pin Defaults to False**

### **What is tested**
Default state of uninitialized pins.

### **Why required**
- Prevents undefined behavior.  
- Ensures deterministic startup.

### **How tested**
- Read pin 99 without writing.  
- Expect false.

---

## ⭐ Summary (GPIO)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑GPIO‑01 | Write/read | HAL correctness | write(5,true) |
| TC‑GPIO‑02 | Default state | Safety | read(99)==false |

---
