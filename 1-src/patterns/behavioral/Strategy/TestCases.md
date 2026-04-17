# CompressionStrategy — Test Cases

## What is tested
Compression strategy interface: `ZipCompression` and `GzipCompression` implementations.

## Why required
Strategy-switching coverage: verifying each algorithm produces a valid compressed output
that decompresses to the original.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-COMP-01 | ZipCompression prefix present in output | Format check | `zip.compress("hello")`; assert starts with expected magic bytes |
| TC-PAT-COMP-02 | GzipCompression output differs from Zip output | Strategy differentiation | Same input to both; assert outputs differ |
| TC-PAT-COMP-03 | Empty input produces empty or minimal output | Edge case | `compress("")`; assert no crash and length 0 or minimal header |
| TC-PAT-COMP-04 | Mutation: remove strategy prefix → TC-01 fails | Mutation | Remove magic bytes; assert TC-01 catches it |
