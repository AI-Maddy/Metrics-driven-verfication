# ⭐ **3) MemoryFaultInjector — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Bit‑flip corruption  
- Poisoning (DEAD pattern)  
- Region overwrite  
- Deterministic corruption  

---

## ✅ **TC‑MFI‑01: No Fault → Buffer Unchanged**

### **What is tested**
Baseline behavior.

### **Why required**
- Ensures injector does not corrupt memory unintentionally.

### **How tested**
- Set NONE.  
- Input buffer `{1,2,3}`.  
- Output must match input.

---

## ✅ **TC‑MFI‑02: Bit‑Flip Flips Exactly One Byte**

### **What is tested**
BIT_FLIP must flip exactly one random byte using XOR 0xFF.

### **Why required**
- Models single‑bit memory corruption (cosmic rays, EMI).  
- Ensures deterministic behavior via seeded RNG.

### **How tested**
- Set BIT_FLIP.  
- Input `{0xAA, 0xBB, 0xCC}`.  
- Expected: exactly one byte flipped.

---

## ✅ **TC‑MFI‑03: Poison Fills Buffer With 0xDE**

### **What is tested**
POISON mode must overwrite entire buffer.

### **Why required**
- Models memory poisoning used in sanitizers.  
- Ensures deterministic overwrite.

### **How tested**
- Set POISON.  
- Input `{1,2,3,4}`.  
- Expected `{0xDE,0xDE,0xDE,0xDE}`.

---

## ✅ **TC‑MFI‑04: Corrupt Region Overwrites First N Bytes**

### **What is tested**
CORRUPT_REGION must overwrite first `param` bytes with 0xAA.

### **Why required**
- Models partial memory corruption.  
- Ensures correct region handling.

### **How tested**
- Set CORRUPT_REGION, param = 2.  
- Input `{1,2,3,4}`.  
- Expected `{0xAA,0xAA,3,4}`.

---

## ⭐ Summary (MemoryFaultInjector)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑MFI‑01 | Pass‑through | Baseline | unchanged buffer |
| TC‑MFI‑02 | Bit‑flip | Memory corruption | one byte flipped |
| TC‑MFI‑03 | Poison | Sanitizer simulation | all bytes = 0xDE |
| TC‑MFI‑04 | Region overwrite | Partial corruption | first N bytes = 0xAA |

---
