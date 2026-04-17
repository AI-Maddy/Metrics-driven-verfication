# Checksum — Test Cases

## What is tested
16-bit one's-complement checksum (Internet checksum per RFC 1071).

## Why required
A wrong checksum implementation silently passes corrupt packets; boundary and
known-value tests are required.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-NET-CS-01 | Known IP header → expected checksum value | Golden vector | Compute over known 20-byte IP header; compare to precomputed result |
| TC-NET-CS-02 | All-zero data → checksum is 0xFFFF | Edge case | Feed 20 zero bytes; assert `checksum == 0xFFFF` |
| TC-NET-CS-03 | Flip one bit → checksum changes | Sensitivity | Flip bit in payload; recompute; assert different |
| TC-NET-CS-04 | Verify: `checksum(data + checksum_word) == 0` | Self-verification | Append computed checksum; verify result == 0 |
