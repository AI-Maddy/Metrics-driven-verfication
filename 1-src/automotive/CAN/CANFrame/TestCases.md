# CANFrame — Test Cases

## What is tested
CAN frame encoding/decoding and DLC/ID validation per ISO 11898.

## Why required
Malformed CAN frames cause bus errors; boundary and negative tests are mandatory in automotive V&V.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AUT-CF-01 | Valid 11-bit ID (0–0x7FF) encodes and decodes correctly | Roundtrip correctness | Sweep min, mid, max IDs; assert decode(encode(id)) == id |
| TC-AUT-CF-02 | DLC 0–8 accepted; DLC 9–15 rejected | DLC validation | Parameterised over all 16 DLC values; check accept/reject |
| TC-AUT-CF-03 | Data bytes preserved for DLC=8 | Payload integrity | Encode 8-byte payload `{0x01…0x08}`; decode and compare byte-for-byte |
| TC-AUT-CF-04 | CRC/checksum mismatch → parse error | Integrity check | Flip one bit in encoded frame; assert `parse()` returns error |
