# ⭐ **4) SafetyArgumentPattern (GSN) — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- GSN structure correctness  
- Claim → Strategy → Evidence linkage  
- No missing argument nodes  
- No dangling claims  

---

## ✅ **TC‑GSN‑01: Top‑Level Goal Exists and Is Unique**

### **What is tested**
There must be exactly one G1.

### **Why required**
- Ensures a single top‑level safety claim.  
- Required for structured argumentation.

### **How tested**
- Parse document.  
- Count occurrences of “Goal (G1)”.  
- Assert count == 1.

---

## ✅ **TC‑GSN‑02: Every Subgoal Has Supporting Evidence**

### **What is tested**
Each G1.x must have at least one evidence node E1.x.

### **Why required**
- Prevents unsupported claims.  
- Required for defensible safety arguments.

### **How tested**
- For each subgoal, check matching evidence exists.

---

## ✅ **TC‑GSN‑03: Strategy Nodes Reference Correct Goals**

### **What is tested**
Strategies must reference the goals they decompose.

### **Why required**
- Ensures argument structure is coherent.  
- Prevents broken argument chains.

### **How tested**
- For each strategy S1.x, verify it references G1.x.

---

## ⭐ Summary (SafetyArgumentPattern)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑GSN‑01 | Single top‑level goal | Argument structure | Count G1 |
| TC‑GSN‑02 | Subgoal evidence | Argument validity | Check E1.x |
| TC‑GSN‑03 | Strategy linkage | Coherence | Check S→G mapping |

---
