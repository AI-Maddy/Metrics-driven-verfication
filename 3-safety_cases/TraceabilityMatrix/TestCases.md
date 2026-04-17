# ⭐ **3) TraceabilityMatrix — Detailed Test‑Case Documentation**

## System Behaviors Under Test

- Requirement → Hazard → SG → Design → Test → Evidence linkage  
- No missing links  
- No orphan requirements  
- No untested requirements  

---

## ✅ **TC‑TM‑01: Every Requirement Has a Linked Hazard**

### **What is tested**
Requirement → Hazard linkage.

### **Why required**
- Ensures requirements are hazard‑driven.  
- Prevents unjustified requirements.

### **How tested**
- For each row, check “Linked Hazard” column is non‑empty.

---

## ✅ **TC‑TM‑02: Every Requirement Has a Test Case**

### **What is tested**
Requirement → Test linkage.

### **Why required**
- Ensures full verification coverage.  
- Required for certification.

### **How tested**
- Check “Test Case” column is non‑empty for all rows.

---

## ✅ **TC‑TM‑03: Every Test Case Has Evidence**

### **What is tested**
Test → Evidence linkage.

### **Why required**
- Ensures test results are documented.  
- Required for audits.

### **How tested**
- Check “Evidence Artifact” column is non‑empty.

---

## ⭐ Summary (TraceabilityMatrix)

| ID | What | Why | How |
|----|------|-----|-----|
| TC‑TM‑01 | Requirement → Hazard | ISO compliance | Check column |
| TC‑TM‑02 | Requirement → Test | Verification completeness | Check column |
| TC‑TM‑03 | Test → Evidence | Audit readiness | Check column |

---
