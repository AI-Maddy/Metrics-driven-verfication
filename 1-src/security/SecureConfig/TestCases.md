# SecureConfig — Test Cases

## What is tested
Secure configuration loader: validates config schema, rejects unknown keys, masks secrets in logs.

## Why required
Misconfigured security parameters (weak key size, wrong algorithm) cause
silent security degradation.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SEC-SC-01 | Valid config loaded successfully | Nominal | Load well-formed config; assert all fields accessible |
| TC-SEC-SC-02 | Unknown key in config → rejected | Schema validation | Add unknown field; assert `ERR_UNKNOWN_KEY` |
| TC-SEC-SC-03 | Secret value not present in log output | Log masking | Load secret; capture log; assert secret not in log string |
| TC-SEC-SC-04 | Key size below minimum → rejected | Security policy | Set 64-bit key (min 128); assert error |
