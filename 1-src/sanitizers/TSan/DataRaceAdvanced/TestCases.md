# TSan DataRaceAdvanced — Test Cases

## What is tested
Advanced data-race patterns: benign-looking races, lock-free races, acquire-release violations.

## Why required
Subtle races on shared flags or pointers are invisible to review; TSan must catch them.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAN-TS-01 | Unsynchronised `bool` flag: TSan reports race | Simple race | Two threads read/write `bool done`; TSan must report |
| TC-SAN-TS-02 | `std::atomic<bool>` with relaxed order: TSan may still flag | Relaxed | Use `memory_order_relaxed`; run TSan; educational check |
| TC-SAN-TS-03 | `std::atomic<bool>` with `seq_cst`: TSan clean | Correct fix | Use `seq_cst`; TSan must not report |
| TC-SAN-TS-04 | Race on pointer dereference detected | Pointer race | Shared raw pointer written without lock; TSan flags |
