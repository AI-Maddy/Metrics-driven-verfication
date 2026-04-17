# MMIO — Test Cases

## What is tested
Memory-mapped I/O register abstraction: read, write, set-bits, clear-bits.

## Why required
Missing `volatile` or wrong mask corrupts peripheral state without compile-time error.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-EMB-MMIO-01 | `write(value)` persists to backing store | Write correctness | Write 0xDEADBEEF; read back; assert equal |
| TC-EMB-MMIO-02 | `setBits(mask)` OR-combines with existing | Bit-set semantics | Set 0x0F over 0xF0; assert result 0xFF |
| TC-EMB-MMIO-03 | `clearBits(mask)` AND-NOT removes bits | Bit-clear semantics | Clear 0x0F over 0xFF; assert result 0xF0 |
| TC-EMB-MMIO-04 | `volatile` qualifier prevents optimisation | Compile-time guarantee | Static assert pointer type is `volatile uint32_t *` |
