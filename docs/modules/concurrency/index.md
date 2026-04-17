---
title: Concurrency & Parallel
icon: material/lightning-bolt
tags: [Concurrency, Parallel, TSan]
---

# :lightning: Concurrency & Parallel

!!! warning "Golden Rule"
    Every concurrency module must be run under **TSan** (`-fsanitize=thread`).
    A test that passes without TSan but fails under TSan is a **bug**, not a false positive.

---

<div class="domain-grid">

<a href="concurrency/" class="domain-card card-concurrency">
<span class="domain-card-icon">🔒</span>
<div class="domain-card-title">Concurrency Primitives</div>
<div class="domain-card-desc">CancellationToken · MPMC queue · RW lock · Thread pool</div>
<div class="domain-card-meta"><span class="badge badge-cpp20">TSan</span></div>
</a>

<a href="system/" class="domain-card card-concurrency">
<span class="domain-card-icon">⚙️</span>
<div class="domain-card-title">System Threading</div>
<div class="domain-card-desc">Producer-consumer · Reader-writer cache · Deadlock pitfall</div>
<div class="domain-card-meta"><span class="badge badge-cpp20">POSIX</span></div>
</a>

<a href="parallel/" class="domain-card card-concurrency">
<span class="domain-card-icon">🔀</span>
<div class="domain-card-title">Parallel Algorithms</div>
<div class="domain-card-desc">Parallel sum · Matrix multiply · False sharing · Thread pool</div>
<div class="domain-card-meta"><span class="badge badge-cpp20">std::execution</span></div>
</a>

<a href="amp-smp/" class="domain-card card-concurrency">
<span class="domain-card-icon">🖥️</span>
<div class="domain-card-title">AMP / SMP</div>
<div class="domain-card-desc">Cross-core signal · NUMA allocator · Per-core queue · SMP buffer</div>
<div class="domain-card-meta"><span class="badge badge-cpp20">acquire/release</span></div>
</a>

</div>
