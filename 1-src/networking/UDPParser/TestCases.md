# UDPParser — Test Cases

## What is tested
UDP datagram parser: source/dest port, length, checksum fields.

## Why required
Incorrect field offsets produce wrong port numbers; fuzz tests catch parser
boundary errors early.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-NET-UDP-01 | Valid 8-byte header parsed correctly | Field extraction | Known packet bytes; assert `srcPort`, `dstPort`, `length` correct |
| TC-NET-UDP-02 | Truncated packet (< 8 bytes) returns error | Length check | Feed 4-byte buffer; assert `ERR_TRUNCATED` |
| TC-NET-UDP-03 | Length field mismatch with buffer size → error | Consistency | Length field = 100, buffer = 8; assert error |
| TC-NET-UDP-04 | Checksum 0x0000 (disabled) accepted | Optional checksum | Checksum field = 0; assert no checksum error |
