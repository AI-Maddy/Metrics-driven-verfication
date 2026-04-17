# InputSanitizer — Test Cases

## What is tested
Input sanitizer: validate alphanumeric name ≤ 32 chars.

## Why required
Fuzzing must confirm the guard covers all boundary conditions; mutation tests
verify each check is load-bearing.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SEC-IS-01 | Valid 16-char alphanumeric name → true | Normal | `isValidName("Hello123")` → true |
| TC-SEC-IS-02 | Empty string → false | Lower boundary | `isValidName("")` → false |
| TC-SEC-IS-03 | 32-char string → true; 33-char → false | Upper boundary | Test exactly 32 and 33 chars |
| TC-SEC-IS-04 | Non-alphanumeric character (e.g. `!`) → false | Character check | `isValidName("hello!")` → false |
| TC-SEC-IS-05 | Fuzz with 10 000 random strings | Fuzz | No crash; returns only true/false |
