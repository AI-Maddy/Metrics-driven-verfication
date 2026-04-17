---
title: Cheat Sheet
icon: material/file-document
---

# :page_facing_up: Cheat Sheet

## :test_tube: GoogleTest Macros

| Macro | Usage |
|-------|-------|
| `EXPECT_EQ(a, b)` | Non-fatal: a == b |
| `EXPECT_NE(a, b)` | a != b |
| `EXPECT_LT(a, b)` | a < b |
| `EXPECT_NEAR(a, b, eps)` | `|a-b| < eps` |
| `EXPECT_THROW(expr, Type)` | expr throws Type |
| `EXPECT_NO_THROW(expr)` | expr doesn't throw |
| `ASSERT_EQ(a, b)` | Fatal: stops test on failure |
| `static_assert(cond)` | Compile-time check |

---

## :shield: Sanitizer Flags

```bash
# AddressSanitizer
-fsanitize=address -fno-omit-frame-pointer

# ThreadSanitizer
-fsanitize=thread

# MemorySanitizer (Clang only)
-fsanitize=memory -fno-omit-frame-pointer

# UndefinedBehaviourSanitizer
-fsanitize=undefined

# ASan + UBSan combo
-fsanitize=address,undefined -fno-omit-frame-pointer
```

---

## :wrench: CMake + CTest

```bash
# Configure
cmake -S . -B build -GNinja -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build build

# Run all tests
cd build && ctest --output-on-failure

# Run with filter
ctest -R "Safety" --output-on-failure

# Run with ASan
cmake -S . -B build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address" -GNinja
```

---

## :bar_chart: Coverage (gcov / lcov)

```bash
cmake -DCMAKE_CXX_FLAGS="--coverage" -DCMAKE_BUILD_TYPE=Debug ..
make && ctest
lcov --capture --directory . --output-file coverage.info
lcov --remove coverage.info '/usr/*' --output-file coverage.info
genhtml coverage.info --output-directory out/
```

---

## :zap: MkDocs Commands

```bash
pip install -r requirements-docs.txt
mkdocs serve          # Live-reload server on :8000
mkdocs build          # Build to site/
mkdocs gh-deploy      # Push to GitHub Pages
```
