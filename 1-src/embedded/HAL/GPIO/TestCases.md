# GPIO HAL — Test Cases

## What is tested
GPIO HAL: `setOutput`, `setInput`, `write`, `read` against a mock register.

## Why required
Incorrect bit manipulation silently writes wrong pin state; register-level
coverage is mandatory for embedded V&V.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-EMB-GPIO-01 | `setOutput()` sets direction bit | Register bit | After `setOutput()`; assert register bit-0 == 1 |
| TC-EMB-GPIO-02 | `setInput()` clears direction bit | Register bit | After `setInput()`; assert register bit-0 == 0 |
| TC-EMB-GPIO-03 | `write(1)` sets data bit; `write(0)` clears it | Data correctness | Toggle pin; read mock register and verify |
| TC-EMB-GPIO-04 | Fault injection: corrupted register value recovered by re-init | Robustness | Set register to 0xFF; call init(); assert register in known state |
