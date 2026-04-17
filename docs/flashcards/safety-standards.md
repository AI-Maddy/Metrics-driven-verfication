---
title: Safety Standards
icon: material/shield
---

# :shield: Safety Standards — Flashcards

> Click to reveal · Press ++f++ to toggle all

<div class="flashcard-grid">
<details class="flashcard">
<summary>What does ASIL stand for and what are the levels?</summary>
<div class="answer">

**Automotive Safety Integrity Level** — from ISO 26262. Levels: **QM** (no safety requirement), **A** (lowest), **B**, **C**, **D** (highest). ASIL-D requires the most stringent V&V including MC/DC.

</div>
</details>
<details class="flashcard">
<summary>What coverage does DO-178C Level A require?</summary>
<div class="answer">

**100% statement coverage, 100% branch coverage, and 100% MC/DC coverage**. Every line of code, every branch, and every independent condition must be exercised by tests.

</div>
</details>
<details class="flashcard">
<summary>What is IEC 62304 and what are its software classes?</summary>
<div class="answer">

Medical device software lifecycle standard. **Class A**: no injury possible. **Class B**: non-serious injury possible. **Class C**: serious injury or death possible. Class C requires full V&V traceability.

</div>
</details>
<details class="flashcard">
<summary>What is IEC 61511?</summary>
<div class="answer">

Process industry functional safety standard (oil & gas, chemical). Defines SIL requirements for Safety Instrumented Functions (SIFs). SIL 1–4 based on probability of dangerous failure on demand.

</div>
</details>
<details class="flashcard">
<summary>What is the difference between IEC 61508 and IEC 61511?</summary>
<div class="answer">

IEC 61508 is the **generic** functional safety standard for electrical/electronic/programmable systems. IEC 61511 is the **sector-specific** derivative for process industry (built on 61508).

</div>
</details>
<details class="flashcard">
<summary>What is a Hazard Analysis?</summary>
<div class="answer">

A systematic identification of hazards (conditions that can lead to harm), their causes, effects, and risk reduction measures. Techniques: FMEA, HAZOP, FTA, FMEDA.

</div>
</details>
<details class="flashcard">
<summary>What is a safety case?</summary>
<div class="answer">

A structured argument (Goal Structuring Notation or assurance case format) that provides **evidence** that a system is acceptably safe for a given application and environment.

</div>
</details>
<details class="flashcard">
<summary>What is Goal Structuring Notation (GSN)?</summary>
<div class="answer">

A graphical notation for safety arguments: **G** (goal/claim) → **S** (strategy for arguing the goal) → **E** (evidence/solution). GSN makes the argument structure explicit and reviewable.

</div>
</details>
<details class="flashcard">
<summary>What is the safe state?</summary>
<div class="answer">

The state a system enters when it detects a fault from which it cannot safely continue operating. The safe state must be defined for every safety function. For a brake controller: brakes ON is the safe state.

</div>
</details>
<details class="flashcard">
<summary>What is fail-safe design?</summary>
<div class="answer">

Designing so that failure **defaults to a safe state** rather than a dangerous one. Example: a pressure relief valve fails **open** (relieves pressure) rather than closed (builds pressure).

</div>
</details>
<details class="flashcard">
<summary>What is a SIL and how is it determined?</summary>
<div class="answer">

**Safety Integrity Level** — a discrete level (1–4) specifying the safety performance required of a safety function. Determined by risk analysis: severity × frequency of hazardous event without the safety function.

</div>
</details>
<details class="flashcard">
<summary>What is an alarm function and why must it be independently tested?</summary>
<div class="answer">

An alarm notifies an operator of a hazardous condition. IEC 61511 requires alarm functions to be **tested independently** — the alarm logic must work even if the process control system has failed.

</div>
</details>
<details class="flashcard">
<summary>What is traceability in safety-critical development?</summary>
<div class="answer">

Bidirectional linkage from **requirement → design → code → test**. Every test must trace to a requirement; every requirement must have at least one test. Required by ISO 26262, DO-178C, IEC 62304.

</div>
</details>
<details class="flashcard">
<summary>What is diagnostic coverage (DC)?</summary>
<div class="answer">

The fraction of dangerous failures detected by built-in diagnostics. High DC (≥99%) means most faults are caught automatically. Combined with hardware failure rates, DC determines the SIL achievable.

</div>
</details>
<details class="flashcard">
<summary>What is the difference between hardware and software SIL?</summary>
<div class="answer">

Hardware SIL is limited by physical failure rates (PFDavg, PFH). Software SIL is achieved through **process rigour** (development methodology, V&V coverage, independence). Both must meet the required SIL.

</div>
</details>
</div>
