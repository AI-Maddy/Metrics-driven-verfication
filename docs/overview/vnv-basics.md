---
title: V&V Basics
icon: material/flask
tags: [Testing, Basics]
---

# :flask: V&V Basics

!!! abstract "What is Verification & Validation?"
    - **Verification**: _Are we building the thing right?_ (unit tests, code review, static analysis)
    - **Validation**: _Are we building the right thing?_ (system tests, acceptance tests, safety case)

---

## :microscope: Unit Testing — White-Box

Unit testing in this repo is **design-aware**: tests are written knowing the internal structure.

=== "Boundary Value Analysis"
    ```cpp
    // Module: PressureValidator — range [0, 200] bar
    TEST(PV, BoundaryAtMin)  { EXPECT_EQ(validate(0.0f),   VALID); }
    TEST(PV, JustBelowMin)   { EXPECT_EQ(validate(-0.1f),  OUT_OF_RANGE); }
    TEST(PV, BoundaryAtMax)  { EXPECT_EQ(validate(200.0f), VALID); }
    TEST(PV, JustAboveMax)   { EXPECT_EQ(validate(200.1f), OUT_OF_RANGE); }
    ```

=== "State-Transition Coverage"
    ```cpp
    // Every (state, event) pair in the transition table must be exercised.
    // CircuitBreaker: CLOSED × {success, failure, threshold_hit}
    //                OPEN    × {timeout, no_timeout}
    //                HALF    × {success, failure}
    TEST(CB, ClosedToOpen) { /* threshold failures */ }
    TEST(CB, OpenToHalf)   { /* clock advance */      }
    TEST(CB, HalfToClose)  { /* one success */        }
    TEST(CB, HalfToOpen)   { /* one failure */        }
    ```

=== "MC/DC Coverage"
    Modified Condition/Decision Coverage — each **condition** independently affects
    the **decision**. Required for ASIL-C/D and DO-178C Level A/B.

    ```cpp
    // Decision: permit = (speed_ok && temp_ok && pressure_ok)
    // Need 4 test vectors showing each condition independently flips decision:
    // T1: (T, T, T) → true
    // T2: (F, T, T) → false   (speed_ok flips it)
    // T3: (T, F, T) → false   (temp_ok flips it)
    // T4: (T, T, F) → false   (pressure_ok flips it)
    ```

---

## :link: SW-SW Integration Testing

Integration tests verify **module pairs** at their API boundary.

| What | How | When |
|------|-----|------|
| API contract | Feed output of A into input of B | After unit tests pass |
| Error propagation | Module A error → Module B fault state | With fault injection |
| Timing interaction | Module A latency < Module B deadline | With mock clock |

---

## :warning: Common Testing Pitfalls

!!! failure "Pitfall: Testing implementation, not behaviour"
    Bad: `EXPECT_EQ(cb.failures_, 3)` (private field)
    Good: `EXPECT_EQ(cb.state(), CBState::OPEN)` (observable behaviour)

!!! failure "Pitfall: Happy-path only"
    Every error path, exception, and boundary must have at least one test.
    Use a coverage tool to find the gaps.

!!! failure "Pitfall: Not testing the guard conditions"
    If you remove a range-check and all tests still pass, your tests are incomplete.
    **Mutation testing** (`mutmut`, `dextool mutate`) automates this.
