# ⭐ **ControlLoop (Robotics Integrated Control Loop)**  
(from Batch 26)

This is one of the richest modules in the entire repository because it integrates:

- **DifferentialDrive** (kinematics)  
- **ComplementaryFilter** (sensor fusion)  
- **MotionQueue** (command queue)  
- **SafetyInterlock** (redundant sensor validation)  

This means the test cases must cover:

- Safety behavior  
- Sensor fusion correctness  
- Queue behavior  
- Kinematic updates  
- State consistency  
- Fault handling  

Below is the full professional V&V‑grade test suite.

---

# ⭐ **ControlLoop — Detailed Test‑Case Documentation**

## System Behaviors Under Test

1. **Redundant heading sensor validation**  
2. **IMU + encoder fusion**  
3. **Motion command queueing and consumption**  
4. **Differential drive kinematics**  
5. **Fail‑safe freeze behavior**  
6. **Deterministic pose updates**

---

# ✅ **TC‑CL‑01: Sensor Mismatch → Robot Freezes Motion**

### **What is tested**
If redundant heading sensors disagree beyond tolerance, the robot must **not move**.

### **Why this test case is required**
- Prevents unsafe motion when orientation sensors disagree.  
- Required for robotics safety standards (ISO 10218, ISO 13849).  
- Ensures SafetyInterlock is correctly integrated.

### **How it is tested**
- Push a motion command `{v=1.0, w=0.0}`.  
- Call `update(imu=0, enc1=1.0, enc2=2.0, dt=0.1)` (large mismatch).  
- Expected: pose remains unchanged (`x=0, y=0, θ=0`).  
- Assert using `EXPECT_NEAR`.

---

# ✅ **TC‑CL‑02: Valid Sensors → Robot Moves Forward**

### **What is tested**
Nominal case: valid redundant sensors allow motion.

### **Why this test case is required**
- Confirms the control loop actually performs motion updates.  
- Ensures SafetyInterlock does not block valid data.  
- Validates integration with DifferentialDrive.

### **How it is tested**
- Push command `{v=1.0, w=0.0}`.  
- Call `update(imu=0, enc1=0.0, enc2=0.0, dt=1.0)`.  
- Expected: `x` increases by ~1.0.  
- Assert `pose.x ≈ 1.0`.

---

# ✅ **TC‑CL‑03: IMU + Encoder Fusion Updates Heading**

### **What is tested**
ComplementaryFilter must combine IMU yaw rate and encoder heading.

### **Why this test case is required**
- Sensor fusion is critical for stable heading estimation.  
- Ensures IMU drift and encoder noise are balanced.  
- Validates integration between modules.

### **How it is tested**
- Push command `{v=0, w=0}` (no translation).  
- Call `update(imuYawRate=1.0 rad/s, encHeading1=0.0, encHeading2=0.0, dt=1.0)`.  
- Expected fused heading ≈ weighted combination (depends on filter α).  
- Assert heading changed from 0.

---

# ✅ **TC‑CL‑04: MotionQueue Provides Next Command**

### **What is tested**
The control loop must pop the next motion command from the queue.

### **Why this test case is required**
- Ensures deterministic command execution.  
- Prevents stale commands from being reused.  
- Validates queue integration.

### **How it is tested**
- Push two commands: `{v=1}`, `{v=2}`.  
- First update → apply command 1.  
- Second update → apply command 2.  
- Assert that the second update uses the second command.

---

# ✅ **TC‑CL‑05: Empty Queue → Robot Stops**

### **What is tested**
If no commands are available, the robot must default to `{v=0, w=0}`.

### **Why this test case is required**
- Prevents unintended motion.  
- Ensures safe idle behavior.  
- Required for deterministic control loops.

### **How it is tested**
- Do not push any commands.  
- Call `update(...)`.  
- Expected: pose does not change.  
- Assert `x`, `y`, `θ` unchanged.

---

# ✅ **TC‑CL‑06: Drift in IMU Does Not Break Heading (Fusion Stability)**

### **What is tested**
ComplementaryFilter must prevent IMU drift from dominating heading.

### **Why this test case is required**
- IMUs drift over time; fusion must remain stable.  
- Ensures long‑term heading correctness.  
- Critical for navigation.

### **How it is tested**
- Simulate IMU drift: yaw rate = `0.1` rad/s for 10 seconds.  
- Encoder heading stays at 0.  
- Expected: fused heading remains bounded (depends on α).  
- Assert heading < some threshold (e.g., < 0.5 rad).

---

# ✅ **TC‑CL‑07: DifferentialDrive Updates Pose Correctly**

### **What is tested**
Kinematic update for differential drive robot.

### **Why this test case is required**
- Ensures correct motion model.  
- Prevents navigation drift.  
- Required for robotics V&V.

### **How it is tested**
- Push command `{v=1.0, w=1.0}`.  
- Call update with dt=1.0.  
- Expected:
  - `x` increases  
  - `y` increases  
  - `θ` increases  
- Assert all three changed appropriately.

---

# ✅ **TC‑CL‑08: Heading From Fusion Overrides Kinematic Heading**

### **What is tested**
The final pose heading must come from the fused heading, not from kinematics.

### **Why this test case is required**
- Ensures consistent heading source.  
- Prevents double‑integration of rotation.  
- Avoids drift.

### **How it is tested**
- Push command `{v=1, w=1}`.  
- Provide IMU yaw rate = 0.  
- Provide encoder heading = 0.  
- Expected: `pose.theta == fusedHeading == 0`.  
- Assert heading is exactly the fused value.

---

# ⭐ Summary Table

| ID | What is tested | Why required | How tested |
|----|----------------|--------------|------------|
| TC‑CL‑01 | Sensor mismatch freeze | Safety | Mismatched encoders → no motion |
| TC‑CL‑02 | Valid motion | Nominal behavior | Valid sensors → forward motion |
| TC‑CL‑03 | IMU+encoder fusion | Stability | Yaw rate + encoder → fused heading |
| TC‑CL‑04 | Queue consumption | Determinism | Two commands → sequential execution |
| TC‑CL‑05 | Empty queue stop | Safety | No commands → no motion |
| TC‑CL‑06 | Fusion drift stability | Long‑term correctness | IMU drift → bounded heading |
| TC‑CL‑07 | Kinematic update | Navigation correctness | v,w → pose change |
| TC‑CL‑08 | Fusion overrides kinematics | Consistency | Heading = fused value |

---
