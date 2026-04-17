---
title: C++ Patterns Q&A
icon: material/puzzle
---

# :puzzle_piece: C++ Patterns — Flashcards

> Click a card to reveal the answer · Press ++f++ to toggle all

<div class="flashcard-grid">
<details class="flashcard">
<summary>What is RAII and why is it important?</summary>
<div class="answer">

**Resource Acquisition Is Initialization** — resources are acquired in constructors and released in destructors. This guarantees release even when exceptions are thrown, eliminating resource leaks.

</div>
</details>
<details class="flashcard">
<summary>What does the Rule of Five say?</summary>
<div class="answer">

If a class needs any of: **destructor, copy constructor, copy assignment, move constructor, move assignment** — it likely needs all five. Missing move operations cause unnecessary copies.

</div>
</details>
<details class="flashcard">
<summary>What is the pImpl idiom?</summary>
<div class="answer">

**Pointer to Implementation** — store implementation in a `unique_ptr` in the .cpp file. Benefits: ABI stability (recompile .cpp only), faster compilation, hide private details from headers.

</div>
</details>
<details class="flashcard">
<summary>What is type erasure in C++?</summary>
<div class="answer">

Storing heterogeneous types behind a uniform interface without virtual dispatch in the user-facing API. `std::function`, `std::any`, and `std::variant` are standard examples.

</div>
</details>
<details class="flashcard">
<summary>What is the Liskov Substitution Principle?</summary>
<div class="answer">

Derived types must be substitutable for their base types without breaking correctness. Example: `Shape* s = new Rectangle(3,4); s->area()` must return 12.0.

</div>
</details>
<details class="flashcard">
<summary>What is the difference between Factory Method and Abstract Factory?</summary>
<div class="answer">

**Factory Method**: one method creates one product type; subclasses decide the concrete type. **Abstract Factory**: creates a *family* of related products; each factory variant creates a consistent set.

</div>
</details>
<details class="flashcard">
<summary>What is the Observer pattern used for?</summary>
<div class="answer">

Decouple a **subject** from **observers** so multiple listeners can react to state changes without the subject knowing their concrete types. Example: UI event dispatch, telemetry callbacks.

</div>
</details>
<details class="flashcard">
<summary>What is zero-cost abstraction?</summary>
<div class="answer">

An abstraction that compiles to the same code as the hand-written version — no extra indirection, no virtual calls, no runtime overhead. C++ templates and `constexpr` are primary tools.

</div>
</details>
<details class="flashcard">
<summary>When would you use std::variant over virtual dispatch?</summary>
<div class="answer">

When the set of types is **closed and known at compile time**, and you want to avoid heap allocation, virtual-call overhead, or vtable indirection. `std::visit` replaces virtual dispatch.

</div>
</details>
<details class="flashcard">
<summary>What makes a move constructor correct?</summary>
<div class="answer">

Transfers ownership of resources from `other` to `this`, then sets `other` to a **valid empty state** (`nullptr`, zero, etc.) so that `other`'s destructor is safe to run.

</div>
</details>
<details class="flashcard">
<summary>What is the Strategy pattern vs. the Template Method pattern?</summary>
<div class="answer">

**Strategy**: algorithm injected at runtime via a pointer/reference. **Template Method**: algorithm skeleton in a base class; subclasses override specific steps. Strategy prefers composition; Template Method uses inheritance.

</div>
</details>
<details class="flashcard">
<summary>What is the Decorator pattern?</summary>
<div class="answer">

Wrap a component in another object that implements the same interface, adding behaviour. Decorators can be stacked. Prefer over subclassing when combinatorial explosion of subclasses would result.

</div>
</details>
<details class="flashcard">
<summary>What does 'noexcept' guarantee?</summary>
<div class="answer">

The function will not propagate exceptions. If it does, `std::terminate()` is called immediately. ISR-safe functions must be `noexcept`. Also enables compiler optimisations (move semantics in containers).

</div>
</details>
<details class="flashcard">
<summary>What is acquire-release memory ordering?</summary>
<div class="answer">

**Release** on a write: all prior writes are visible before this one. **Acquire** on a read: all subsequent reads see everything prior to the release. Together they create a happens-before relationship between threads.

</div>
</details>
<details class="flashcard">
<summary>What is the Command pattern?</summary>
<div class="answer">

Encapsulate a request as an object with `execute()` (and optionally `undo()`). Enables undo stacks, queued execution, and logging. Each command is independently testable.

</div>
</details>
</div>
