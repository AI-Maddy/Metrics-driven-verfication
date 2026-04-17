---
title: Testing Concepts
icon: material/flask
---

# :flask: Testing Concepts — Flashcards

> Click to reveal · Press ++f++ to toggle all

<div class="flashcard-grid">
<details class="flashcard">
<summary>What is MC/DC coverage?</summary>
<div class="answer">

**Modified Condition/Decision Coverage** — each condition in a compound Boolean decision must independently affect the outcome. Required for ASIL-C/D (ISO 26262) and DO-178C Level A/B.

</div>
</details>
<details class="flashcard">
<summary>What is mutation testing?</summary>
<div class="answer">

Automatically introduce small code changes (mutations) and verify that at least one test fails. If all tests still pass after removing a range check, the test suite is incomplete.

</div>
</details>
<details class="flashcard">
<summary>What is boundary value analysis?</summary>
<div class="answer">

Test at the **boundary** and just outside it. For range [0, 100]: test -1, 0, 1, 99, 100, 101. Bugs cluster at boundaries because off-by-one errors are the most common.

</div>
</details>
<details class="flashcard">
<summary>What is state-transition coverage?</summary>
<div class="answer">

Exercise every (state, event) pair defined in the FSM transition table. For N states and M events, you need up to N×M test vectors. Every defined transition must be covered.

</div>
</details>
<details class="flashcard">
<summary>What does TSan detect?</summary>
<div class="answer">

**Thread Sanitizer** detects: data races (unsynchronised access to shared memory), lock-order inversions (potential deadlocks), misuse of thread primitives. Run with `-fsanitize=thread`.

</div>
</details>
<details class="flashcard">
<summary>What does ASan detect?</summary>
<div class="answer">

**Address Sanitizer** detects: heap buffer overflows, heap use-after-free, stack buffer overflow, use-after-return, use-after-scope, double-free, invalid free. Run with `-fsanitize=address`.

</div>
</details>
<details class="flashcard">
<summary>What does UBSan detect?</summary>
<div class="answer">

**Undefined Behaviour Sanitizer** detects: signed integer overflow, null pointer dereference, misaligned pointer access, division by zero, invalid enum value. Run with `-fsanitize=undefined`.

</div>
</details>
<details class="flashcard">
<summary>What is TMR and when is it used?</summary>
<div class="answer">

**Triple Modular Redundancy** — three independent channels compute the same result; a voter selects the majority output. Used in avionics, space systems, and nuclear when a single hardware fault must not cause failure.

</div>
</details>
<details class="flashcard">
<summary>What is design-aware testing?</summary>
<div class="answer">

Writing tests that reflect the **design intent** (state machine transitions, invariants, safety properties) rather than just the code structure. Tests validate *what the module is supposed to do*, not *how it does it*.

</div>
</details>
<details class="flashcard">
<summary>What is the difference between verification and validation?</summary>
<div class="answer">

**Verification**: Are we building the thing right? (code reviews, unit tests, static analysis). **Validation**: Are we building the right thing? (system tests, customer acceptance, safety case).

</div>
</details>
<details class="flashcard">
<summary>What is a safety interlock?</summary>
<div class="answer">

A mechanism that prevents a hazardous command from being executed unless all preconditions are met. Must be independently verified — each condition tested independently to ensure no single bypass path exists.

</div>
</details>
<details class="flashcard">
<summary>What is WCET and why does it matter?</summary>
<div class="answer">

**Worst-Case Execution Time** — the maximum time a task can take in any input scenario. Real-time systems must guarantee that every task meets its deadline; WCET is measured or proven analytically.

</div>
</details>
<details class="flashcard">
<summary>What is a proof-test interval?</summary>
<div class="answer">

The time between periodic functional tests of a safety function (IEC 61511 / IEC 61508). If a SIL-2 function fails undetected between tests, it creates a hazardous window. Shorter intervals reduce risk.

</div>
</details>
<details class="flashcard">
<summary>What is the difference between black-box and white-box testing?</summary>
<div class="answer">

**Black-box**: test against the specification only; no knowledge of internals. **White-box** (structural): use knowledge of code paths, branches, and conditions to design tests that cover specific structure.

</div>
</details>
<details class="flashcard">
<summary>What is a test oracle?</summary>
<div class="answer">

A mechanism to determine whether a test result is correct. Oracles can be: explicit expected values, differential testing (two implementations agree), metamorphic relations, or mathematical bounds.

</div>
</details>
<details class="flashcard">
<summary>When should you use `static_assert` in tests?</summary>
<div class="answer">

When the property can be checked at **compile time**: type traits (`is_copy_constructible`, `is_nothrow_move_constructible`), sizeof constraints, alignment, template parameter bounds.

</div>
</details>
</div>
