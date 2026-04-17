# ⭐ **4) PacketScheduler — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Time‑slot ordering  
- Deterministic flush behavior  
- Stability under multiple packets  
- Slot collision handling  

---

## ✅ **TC‑SCH‑01: Packets Are Ordered by Slot**

### **What is tested**
Scheduler must sort packets by slot before transmission.

### **Why required**
- TSN/AFDX require deterministic ordering.  
- Prevents jitter and timing violations.

### **How tested**
- Schedule packet A at slot 10.  
- Schedule packet B at slot 5.  
- Flush.  
- Assert order is B then A.

---

## ✅ **TC‑SCH‑02: Packets With Same Slot Preserve Insertion Order**

### **What is tested**
Stable sort behavior.

### **Why required**
- Deterministic behavior required for certification.  
- Prevents nondeterministic jitter.

### **How tested**
- Schedule A at slot 5.  
- Schedule B at slot 5.  
- Flush.  
- Assert order is A then B.

---

## ✅ **TC‑SCH‑03: Flush Clears Queue**

### **What is tested**
After flush, scheduler must be empty.

### **Why required**
- Prevents stale packets from being retransmitted.  
- Ensures correct cycle‑based scheduling.

### **How tested**
- Schedule packets.  
- Flush.  
- Flush again.  
- Expect empty vector.

---

## ⭐ Summary (PacketScheduler)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑SCH‑01 | Slot ordering | TSN determinism | slot 5 then 10 |
| TC‑SCH‑02 | Stable ordering | Certification | same slot → FIFO |
| TC‑SCH‑03 | Queue reset | Safety | flush twice |

---
