---
title: Design Patterns
icon: material/puzzle
tags: [Patterns, GoF, Idioms]
---

# :puzzle_piece: Design Patterns

> 12 GoF patterns implemented in modern C++, plus 4 C++ idioms.

---

## :building_construction: Pattern Categories

=== "Behavioral (5)"
    | Pattern | Intent | Location |
    |---------|--------|---------|
    | Command | Encapsulate request as object with `execute()`/`undo()` | `patterns/Command` |
    | Observer | Subject notifies registered observers on change | `patterns/Observer` |
    | State | Delegate behaviour to active state object | `patterns/State` |
    | Strategy | Swap algorithm at runtime through common interface | `patterns/Strategy` |
    | Template Method | Define algorithm skeleton in base class | _(via C++ policy classes)_ |

=== "Creational (3)"
    | Pattern | Intent | Location |
    |---------|--------|---------|
    | Factory Method | Create product without coupling to concrete type | `patterns/creational/Factory` |
    | Singleton | Thread-safe single instance (Meyers) | `patterns/creational/Singleton` |
    | Builder | Fluent step-by-step construction with mandatory field enforcement | `patterns/creational/Builder` |

=== "Structural (4)"
    | Pattern | Intent | Location |
    |---------|--------|---------|
    | Adapter | Bridge incompatible interfaces | `patterns/structural/Adapter` |
    | Decorator | Wrap to add behaviour transparently | `patterns/structural/Decorator` |
    | Composite | Treat leaf and container uniformly (recursive tree) | `patterns/structural/Composite` |
    | Facade | Unified entry point to complex subsystem | `patterns/structural/Facade` |

=== "C++ Idioms (4)"
    | Idiom | Intent | Location |
    |-------|--------|---------|
    | NonCopyable | Delete copy via CRTP | `idioms/NonCopyable` |
    | pImpl | ABI stability, compile-time firewall | `idioms/pImpl` |
    | TypeErasure | Heterogeneous callable storage (like `std::function`) | `idioms/TypeErasure` |
    | ZeroCost | Policy-based compile-time dispatch with no overhead | `idioms/ZeroCost` |
