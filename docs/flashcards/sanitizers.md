---
title: Sanitizers Q&A
icon: material/bug
---

# :bug: Sanitizers — Flashcards

> Click to reveal · Press ++f++ to toggle all

<div class="flashcard-grid">
<details class="flashcard">
<summary>What sanitizer detects heap buffer overflow?</summary>
<div class="answer">

**ASan** (AddressSanitizer). Run with `-fsanitize=address`. Reports `heap-buffer-overflow` with the allocation site and access location.

</div>
</details>
<details class="flashcard">
<summary>What sanitizer detects use-after-free?</summary>
<div class="answer">

**ASan** (AddressSanitizer). Reports `heap-use-after-free` showing the free site and the illegal access.

</div>
</details>
<details class="flashcard">
<summary>What sanitizer detects data races?</summary>
<div class="answer">

**TSan** (ThreadSanitizer). Run with `-fsanitize=thread`. Reports `DATA RACE` with both threads' stack traces.

</div>
</details>
<details class="flashcard">
<summary>What sanitizer detects uninitialised memory use?</summary>
<div class="answer">

**MSan** (MemorySanitizer, Clang only). Run with `-fsanitize=memory`. Reports `use-of-uninitialized-value`.

</div>
</details>
<details class="flashcard">
<summary>What sanitizer detects signed integer overflow?</summary>
<div class="answer">

**UBSan** (UndefinedBehaviourSanitizer). Run with `-fsanitize=undefined`. Reports `signed integer overflow: 2147483647 + 1 cannot be represented`.

</div>
</details>
<details class="flashcard">
<summary>Can you run ASan and TSan together?</summary>
<div class="answer">

**No** — they are mutually exclusive. ASan replaces the allocator; TSan instruments memory accesses differently. Run them in separate CI jobs.

</div>
</details>
<details class="flashcard">
<summary>What is use-after-return?</summary>
<div class="answer">

Accessing a stack variable after the function that allocated it has returned. ASan with `-fsanitize-address-use-after-return=always` detects this by moving stack frames to the heap.

</div>
</details>
<details class="flashcard">
<summary>What does 'relaxed' memory order mean under TSan?</summary>
<div class="answer">

TSan may flag `memory_order_relaxed` atomics used as synchronisation flags as races, because relaxed ordering provides no synchronisation — it only guarantees atomicity of the access, not ordering.

</div>
</details>
<details class="flashcard">
<summary>What is Valgrind Memcheck?</summary>
<div class="answer">

A dynamic analysis tool that detects memory errors without recompiling. Slower than ASan (~20×) but requires no source changes. Reports invalid reads/writes, uninitialized memory, memory leaks.

</div>
</details>
<details class="flashcard">
<summary>What is the LSAN leak sanitizer?</summary>
<div class="answer">

**LeakSanitizer** — detects memory leaks at program exit. Enabled automatically with `-fsanitize=address` on Linux. Reports live allocations that were never freed.

</div>
</details>
<details class="flashcard">
<summary>When is UBSan not enough?</summary>
<div class="answer">

UBSan catches **defined** undefined-behaviour patterns at runtime. It cannot catch: logic errors, algorithm bugs, wrong output, or UB the compiler already eliminated before runtime.

</div>
</details>
<details class="flashcard">
<summary>What compiler flag enables all common sanitizers in one build?</summary>
<div class="answer">

`-fsanitize=address,undefined` covers ASan + UBSan. Add `-fsanitize-recover=all` to continue running after first error. Use `-fno-omit-frame-pointer` for better stack traces.

</div>
</details>
</div>
