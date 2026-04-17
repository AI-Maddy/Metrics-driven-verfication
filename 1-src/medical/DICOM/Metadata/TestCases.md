# DICOM Metadata — Test Cases

## What is tested
DICOM tag parsing: patient ID, modality, image dimensions from tag dictionary.

## Why required
Incorrect metadata extraction leads to misidentified scans; IEC 62304 requires
field-level testing.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MED-DCM-01 | Patient ID tag (0010,0020) extracted correctly | Tag mapping | Parse sample DICOM bytes; assert `getPatientID() == "TEST001"` |
| TC-MED-DCM-02 | Modality tag (0008,0060) returns "CT" for CT file | Modality mapping | Known CT snippet; assert `getModality() == "CT"` |
| TC-MED-DCM-03 | Missing mandatory tag raises `DicomError` | Error handling | Omit PatientID tag; assert exception |
| TC-MED-DCM-04 | Non-DICOM file returns parse failure | Robustness | Pass random bytes; assert error, no crash |
