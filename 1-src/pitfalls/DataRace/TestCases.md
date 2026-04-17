# DataRace — Test Cases

## What is tested
Data-race pitfall: unsynchronised counter vs mutex-protected counter.

## Why required
Data races produce non-deterministic wrong results; TSan must detect the race
and the fix must eliminate it.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PIT-DC-01 | Unsafe counter: final value likely wrong | Race effect | 10 threads × 10 K increments; assert final value often ≠ 100 K |
| TC-PIT-DC-02 | Unsafe counter: TSan reports data race | TSan detection | Run under `-fsanitize=thread`; assert TSan error reported |
| TC-PIT-DC-03 | Safe (mutex) counter: final value always 100 000 | Correct fix | Same test; assert == 100 000 every run |
| TC-PIT-DC-04 | Safe counter: TSan reports no race | TSan clean | Run under TSan; assert no error |
