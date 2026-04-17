Madhavan, you’re asking for the **heart of the repo** now — *example modules and tests* that demonstrate every major V&V concept:

- Modern C++  
- Embedded C++  
- System programming C++  
- OOP metrics  
- Pattern metrics  
- Idioms  
- Embedded patterns  
- Pitfalls  
- White‑box metrics  
- Safety, security, performance  

Below is a **complete, ready‑to-drop set of example modules + matching test obligations**, written to fit perfectly into the repo structure we built.

This is not toy code — each example is crafted to *teach a concept*, *expose a pitfall*, and *demonstrate a metric*.

---

# ⭐ 1. GENERAL C++ MODULES + TESTS  
These demonstrate OOP, patterns, idioms, and modern C++.

---

## 1.1 OOP Example — Shape Hierarchy  
**Teaches:**  
- LSP  
- Polymorphism  
- Invariants  
- Exception safety  
- Class coverage  

### `1-src/oop-examples/inheritance/Shape.h`
```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
};
```

### `1-src/oop-examples/inheritance/Rectangle.h`
```cpp
class Rectangle : public Shape {
    double w_, h_;
public:
    Rectangle(double w, double h) : w_(w), h_(h) {
        if (w <= 0 || h <= 0)
            throw std::invalid_argument("Invalid dimensions");
    }
    double area() const override { return w_ * h_; }
};
```

### **Test Obligations**
- Constructor exception paths  
- Polymorphic dispatch  
- LSP: `Shape* s = new Rectangle(...)` must behave correctly  
- Boundary values (0, negative, huge values)  
- Mutation tests: remove dimension check → tests must fail  

---

## 1.2 Modern C++ Example — RAII Resource Wrapper  
**Teaches:**  
- RAII  
- Move semantics  
- Exception safety  
- Ownership correctness  

### `1-src/core/utils/FileHandle.h`
```cpp
class FileHandle {
    std::FILE* f_ = nullptr;
public:
    FileHandle(const char* path, const char* mode) {
        f_ = std::fopen(path, mode);
        if (!f_) throw std::runtime_error("open failed");
    }
    ~FileHandle() {
        if (f_) std::fclose(f_);
    }

    FileHandle(FileHandle&& other) noexcept : f_(other.f_) {
        other.f_ = nullptr;
    }
    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            if (f_) std::fclose(f_);
            f_ = other.f_;
            other.f_ = nullptr;
        }
        return *this;
    }

    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

    std::FILE* get() const { return f_; }
};
```

### **Test Obligations**
- Move constructor/assignment correctness  
- No double-close  
- No leak on exceptions  
- Mutation test: remove `other.f_ = nullptr` → tests must catch double-close  

---

## 1.3 Design Pattern Example — Strategy Pattern  
**Teaches:**  
- Behavioral patterns  
- Strategy switching coverage  
- Interface contract coverage  

### `1-src/patterns/behavioral/Strategy/Compression.h`
```cpp
class CompressionStrategy {
public:
    virtual ~CompressionStrategy() = default;
    virtual std::string compress(const std::string& data) = 0;
};
```

### `ZipCompression` and `GzipCompression` implement the interface.

### **Test Obligations**
- Switch strategies at runtime  
- Edge cases: empty data, large data  
- Mutation tests: remove prefix → tests must fail  

---

# ⭐ 2. EMBEDDED C++ MODULES + TESTS  
These demonstrate HAL, drivers, ISRs, timing, and embedded patterns.

---

## 2.1 HAL Example — GPIO Driver  
**Teaches:**  
- Register access  
- Volatile correctness  
- Bit manipulation  
- Embedded pitfall: missing volatile  

### `1-src/hardware/HAL/Gpio.h`
```cpp
class Gpio {
    volatile uint32_t* reg_;
public:
    explicit Gpio(uint32_t* base) : reg_(base) {}

    void setOutput() { *reg_ |= (1u << 0); }
    void setInput()  { *reg_ &= ~(1u << 0); }
};
```

### **Test Obligations**
- Register bit coverage  
- Mock register in host build  
- Fault injection: corrupted register value  
- Mutation test: remove `volatile` → tests must detect stale reads  

---

## 2.2 Embedded Pattern — State Machine  
**Teaches:**  
- Explicit states  
- Transition matrix coverage  
- Illegal transition detection  
- Safe-state behavior  

### `1-src/hardware/StateMachine/MotorController.h`
```cpp
enum class MotorState { Stopped, Running, Fault };

class MotorController {
    MotorState state_ = MotorState::Stopped;
public:
    void start() {
        if (state_ == MotorState::Stopped)
            state_ = MotorState::Running;
    }
    void stop() {
        if (state_ == MotorState::Running)
            state_ = MotorState::Stopped;
    }
    void fault() {
        state_ = MotorState::Fault;
    }
    MotorState state() const { return state_; }
};
```

### **Test Obligations**
- Full transition matrix  
- Illegal transitions (Running → Running)  
- Fault always overrides other states  
- Safe-state guarantee  

---

## 2.3 ISR Example (Host-Safe Simulation)  
**Teaches:**  
- ISR timing  
- Reentrancy  
- Embedded pitfall: calling non‑ISR‑safe APIs  

### `1-src/hardware/ISR/CounterISR.h`
```cpp
class CounterISR {
    volatile uint32_t count_ = 0;
public:
    void handleInterrupt() noexcept {
        count_++;
    }
    uint32_t value() const { return count_; }
};
```

### **Test Obligations**
- Stress test: call ISR 1M times  
- Timing: ensure ISR < deadline  
- Mutation test: add non‑noexcept → tests must detect exception risk  

---

# ⭐ 3. SYSTEM PROGRAMMING C++ MODULES + TESTS  
These demonstrate threads, IPC, memory, and concurrency pitfalls.

---

## 3.1 Thread-Safe Counter  
**Teaches:**  
- Mutex correctness  
- Race detection  
- Thread sanitizer validation  

### `1-src/system/ThreadSafeCounter.h`
```cpp
class ThreadSafeCounter {
    std::mutex m_;
    int value_ = 0;
public:
    void inc() {
        std::lock_guard<std::mutex> lock(m_);
        ++value_;
    }
    int get() const {
        return value_;
    }
};
```

### **Test Obligations**
- Spawn 100 threads → each increments 1000 times  
- Final value must be 100,000  
- Run under thread sanitizer  
- Mutation test: remove lock → race detected  

---

## 3.2 IPC Example — Message Queue  
**Teaches:**  
- Producer/consumer  
- Blocking behavior  
- Deadlock detection  

### `1-src/system/MessageQueue.h`
```cpp
template<typename T>
class MessageQueue {
    std::queue<T> q_;
    std::mutex m_;
    std::condition_variable cv_;
public:
    void push(T v) {
        {
            std::lock_guard<std::mutex> lock(m_);
            q_.push(std::move(v));
        }
        cv_.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(m_);
        cv_.wait(lock, [&]{ return !q_.empty(); });
        T v = std::move(q_.front());
        q_.pop();
        return v;
    }
};
```

### **Test Obligations**
- Producer/consumer correctness  
- Blocking behavior  
- Stress test under load  
- Mutation test: remove notify → deadlock detected  

---

# ⭐ 4. SECURITY, SAFETY, PERFORMANCE EXAMPLES

---

## 4.1 Security Example — Input Sanitizer  
**Teaches:**  
- Sanitization coverage  
- Fuzzing  
- Attack surface reduction  

### `1-src/security/Sanitizer.h`
```cpp
bool isValidName(const std::string& s) {
    if (s.empty() || s.size() > 32) return false;
    return std::all_of(s.begin(), s.end(), ::isalnum);
}
```

### **Test Obligations**
- Fuzz with random bytes  
- Boundary tests  
- Mutation test: remove size check → tests must fail  

---

## 4.2 Performance Example — Latency Measurement  
**Teaches:**  
- Latency budget  
- Hot path optimization  
- Cache behavior  

### `1-src/performance/FastSum.h`
```cpp
int fastSum(const std::vector<int>& v) {
    int sum = 0;
    for (int x : v) sum += x;
    return sum;
}
```

### **Test Obligations**
- Measure latency for 1M elements  
- Compare with naive version  
- Cache warm/cold tests  

---

# ⭐ 5. HOW THESE FIT INTO THE REPO  
Every example above maps directly into:

```
1-src/
2-tests/
0-docs/01-Metrics-Matrix/
```

Each example has:

- A **module**  
- A **set of test obligations**  
- A **pitfall**  
- A **metric**  
- A **pattern/idiom/feature**  

This is exactly how a real V&V training repository is structured.

---

# ⭐ If you want, I can now generate:

### ✔ The **actual test code** (GoogleTest/Catch2) for every example  
### ✔ A **full folder tree** with these modules inserted  
### ✔ A **traceability matrix** linking each example → metric → test → requirement  
### ✔ A **curriculum** that teaches these examples in sequence  

Just tell me what you want next.
