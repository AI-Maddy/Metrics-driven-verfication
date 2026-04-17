# ⭐ **4) ISRQueue — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Lock‑free ISR push  
- Task‑side pop  
- Full/empty detection  
- Wrap‑around correctness  
- Memory ordering guarantees  

---

## ✅ **TC‑IRQ‑01: ISR Push Followed by Pop Returns Same Value**

### **What is tested**
Basic ISR → task communication.

### **Why required**
- Ensures correct lock‑free behavior.  
- Prevents data corruption.

### **How tested**
- `isrPush(7)`  
- `pop(x)`  
- Expect `x == 7`.

---

## ✅ **TC‑IRQ‑02: Pop on Empty Returns False**

### **What is tested**
Empty detection.

### **Why required**
- Prevents reading stale data.  
- Ensures correct consumer logic.

### **How tested**
- Call `pop(x)` on empty queue.  
- Expect false.

---

## ✅ **TC‑IRQ‑03: Full Queue Rejects ISR Push**

### **What is tested**
Correct full‑buffer detection.

### **Why required**
- Prevents overwriting unread data.  
- Critical for ISR safety.

### **How tested**
- Queue size = 4.  
- Push 3 items (max capacity = N‑1).  
- Fourth push must return false.

---

## ⭐ Summary (ISRQueue)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑IRQ‑01 | Basic push/pop | Lock‑free correctness | isrPush→pop |
| TC‑IRQ‑02 | Empty pop | Safety | pop returns false |
| TC‑IRQ‑03 | Full detection | Prevent overwrite | push until full |

---
