# Composite — Test Cases

## What is tested
File-system composite: leaf File and Directory container; recursive size computation.

## Why required
Recursive tree operations must accumulate correctly at all levels; off-by-one
errors in child traversal produce wrong totals.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-CMP-01 | File reports its own size | Leaf | `File("a.txt", 100).size()` → 100 |
| TC-PAT-CMP-02 | Empty directory reports size 0 | Empty composite | `Directory("root").size()` → 0 |
| TC-PAT-CMP-03 | Directory with two files sums their sizes | Flat composite | Add 100 + 200 byte files; assert dir.size() == 300 |
| TC-PAT-CMP-04 | Nested directory: root size includes all descendants | Recursive | Nested structure 100 + 50; assert root.size() == 150 |
