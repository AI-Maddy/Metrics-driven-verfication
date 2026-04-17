# ⭐ **3) RDMAMemory — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Memory registration  
- Handle validity  
- Deregistration  
- Error handling  

---

## ✅ **TC‑RDMA‑01: Register Region Returns Valid Handle**

### **What is tested**
Registration returns a unique handle.

### **Why required**
- RDMA verbs depend on handle‑based access.  
- Ensures handle generation logic works.

### **How tested**
- Register buffer.  
- Assert handle != 0.

---

## ✅ **TC‑RDMA‑02: get(handle) Returns Correct Region**

### **What is tested**
Correct mapping from handle → memory region.

### **Why required**
- Ensures NIC can access correct memory.  
- Prevents DMA into wrong region.

### **How tested**
- Register buffer of known size.  
- Call `get(handle)`.  
- Assert returned pointer and length match.

---

## ✅ **TC‑RDMA‑03: Invalid Handle Throws Exception**

### **What is tested**
Error handling for unknown handles.

### **Why required**
- Prevents undefined behavior.  
- Required for safety and correctness.

### **How tested**
- Call `get(9999)`.  
- Expect `std::runtime_error`.

---

## ⭐ Summary (RDMAMemory)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑RDMA‑01 | Registration | Handle correctness | registerRegion |
| TC‑RDMA‑02 | Lookup | DMA safety | get(handle) |
| TC‑RDMA‑03 | Invalid handle | Safety | get(bad) throws |

---
