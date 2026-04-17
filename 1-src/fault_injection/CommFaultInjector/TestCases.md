# ⭐ **1) CommFaultInjector — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Packet corruption  
- Packet loss  
- Packet duplication  
- Packet delay buffering  
- Deterministic behavior  

---

## ✅ **TC‑CFI‑01: No Fault → Packet Passes Through**

### **What is tested**
Packet must be returned unchanged when no fault is configured.

### **Why required**
- Ensures injector does not alter data unintentionally.  
- Baseline correctness for all communication pipelines.

### **How tested**
- Set fault = NONE.  
- Input packet `{1,2,3}`.  
- Output must be exactly `{1,2,3}`.

---

## ✅ **TC‑CFI‑02: Corrupt Fault Flips First Byte**

### **What is tested**
CORRUPT mode must flip the first byte using XOR 0xFF.

### **Why required**
- Simulates bit‑level corruption (EMI, CRC failures).  
- Ensures deterministic corruption pattern.

### **How tested**
- Set fault = CORRUPT.  
- Input `{0x12, 0x34}`.  
- Expected output `{0xED, 0x34}`.

---

## ✅ **TC‑CFI‑03: Loss Fault Drops Packet**

### **What is tested**
LOSS mode must return an empty vector.

### **Why required**
- Models dropped frames (buffer overflow, EMI).  
- Ensures downstream logic handles missing packets.

### **How tested**
- Set fault = LOSS.  
- Input `{1,2,3}`.  
- Expected output: empty list.

---

## ✅ **TC‑CFI‑04: Duplicate Fault Returns Packet Twice**

### **What is tested**
DUPLICATE mode must return two identical packets.

### **Why required**
- Models retransmission or NIC duplication.  
- Ensures downstream logic handles duplicates.

### **How tested**
- Set fault = DUPLICATE.  
- Input `{9}`.  
- Expected output: `{{9}, {9}}`.

---

## ✅ **TC‑CFI‑05: Delay Fault Buffers Packets Until Threshold**

### **What is tested**
DELAY mode must buffer packets until `param` packets have been queued.

### **Why required**
- Models network jitter, queueing, and congestion.  
- Ensures deterministic delay behavior.

### **How tested**
- Set fault = DELAY, param = 3.  
- Call apply three times with packets A, B, C.  
- Expected:
  - First call → no output  
  - Second call → no output  
  - Third call → output = A  

---

## ⭐ Summary (CommFaultInjector)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑CFI‑01 | Pass‑through | Baseline correctness | NONE → same packet |
| TC‑CFI‑02 | Corruption | EMI simulation | XOR first byte |
| TC‑CFI‑03 | Loss | Robustness | empty output |
| TC‑CFI‑04 | Duplication | Retransmission | two packets |
| TC‑CFI‑05 | Delay | Jitter modeling | buffer until threshold |

---
