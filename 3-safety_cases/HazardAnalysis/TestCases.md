# ⭐ **2) HazardAnalysisTemplate — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Hazard completeness  
- Risk assessment correctness  
- ASIL/DAL assignment  
- Safety goal derivation  

---

## ✅ **TC‑HARA‑01: Every Hazard Has Severity, Exposure, Controllability**

### **What is tested**
Each hazard must have a complete risk assessment.

### **Why required**
- Required for ASIL/DAL determination.  
- Prevents incomplete hazard analysis.

### **How tested**
- Parse hazard table.  
- Assert S/E/C fields are non‑empty for each hazard.

---

## ✅ **TC‑HARA‑02: ASIL/DAL Is Correctly Derived From S/E/C**

### **What is tested**
ASIL/DAL must match the S/E/C combination.

### **Why required**
- Ensures correct safety integrity level.  
- Prevents under‑ or over‑classification.

### **How tested**
- For each hazard:  
  - Compute expected ASIL/DAL using standard tables.  
  - Compare with documented ASIL/DAL.

---

## ✅ **TC‑HARA‑03: Every Hazard Produces at Least One Safety Goal**

### **What is tested**
Hazards must lead to safety goals.

### **Why required**
- Ensures no hazard is left unmitigated.  
- Required for certification.

### **How tested**
- Extract hazards.  
- Extract SG‑H1, SG‑H2, etc.  
- Assert each hazard ID appears in at least one SG.

---

## ⭐ Summary (HazardAnalysisTemplate)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑HARA‑01 | Complete risk fields | Risk correctness | Check S/E/C |
| TC‑HARA‑02 | Correct ASIL/DAL | Safety integrity | Recompute ASIL |
| TC‑HARA‑03 | Hazard → SG mapping | Hazard mitigation | Cross‑reference |

---
