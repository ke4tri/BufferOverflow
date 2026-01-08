# Arduino Buffer Overflow Tutorial

**A physical visualization of memory corruption using LEDs**

This project uses an Arduino to demonstrate **buffer overflows** — one of the most common and critical security vulnerabilities in software.  
By connecting LEDs to the Arduino, we can *see* when a memory write goes out of bounds and corrupts adjacent variables.

---

## 🎯 Project Goal

To physically visualize how writing more data than a buffer can hold (**overflowing**) corrupts neighboring memory.

- **Safe Input**: Data stays in the buffer → LEDs stay **OFF**
- **Unsafe Input**: Data overflows the buffer → Overwrites control flags → LEDs turn **ON**

---

## 🛠 Hardware Setup

### Components
- 1× Arduino (Uno, Nano, or similar)
- 3× LEDs (Red, Green, Yellow, etc.)
- 3× Resistors (220Ω – 330Ω)
- Jumper wires
- Breadboard

### Wiring Diagram

Connect the LEDs to digital pins **8, 9, and 10**.  
Ensure **every LED has a resistor in series** to ground.

| Arduino Pin | Connection | Function |
|------------|-----------|----------|
| Pin 8 | Resistor → LED 1 | Controlled by **Bit 0** of `flags` |
| Pin 9 | Resistor → LED 2 | Controlled by **Bit 1** of `flags` |
| Pin 10 | Resistor → LED 3 | Controlled by **Bit 2** of `flags` |
| GND | LED Cathodes (–) | Common Ground |

---

## 💻 Code Overview

The core of this demonstration is this C++ structure:

```cpp
#define BUF_SIZE 8

struct Packet {
  char buf[BUF_SIZE]; // A buffer of exactly 8 bytes
  uint8_t flags;      // The next byte in memory (controls LEDs)
};
```

In computer memory, `buf` and `flags` are **neighbors**.  
If we write **9 bytes** into `buf` without checking the size, the **9th byte spills over** and overwrites `flags`.

---

## ⚠️ The Vulnerability

In **UNSAFE mode** (default), the code writes bytes without checking bounds:

```cpp
// UNSAFE: Overflow allowed
((uint8_t*)p.buf)[i] = val;
```

This is intentional for educational purposes.

---

## 🚀 How to Run the Demo

1. Open `buffer_overflow.ino` in the Arduino IDE
2. Verify vulnerable mode is enabled:
   ```cpp
   #define SAFE_COPY 0
   ```
3. Connect your Arduino and upload the sketch
4. Open **Serial Monitor**
   - Baud Rate: **115200**
   - Line Ending: **Newline**

---

## 🧪 Tutorial Walkthrough

### Experiment 1: The Safe Zone
**Input**
```
hello
```
- Length: 5 bytes  
- Result: LEDs **OFF**  
- Why: Fits inside the 8-byte buffer

---

### Experiment 2: The Edge
**Input**
```
12345678
```
- Length: 8 bytes  
- Result: LEDs **OFF**  
- Why: Buffer is exactly full, no overflow yet

---

### Experiment 3: Overflow (Trigger LED 2)
**Input**
```
AAAAAAAAB
```
- Length: 9 bytes  
- Result: **LED 2 ON**

**Why**
- First 8 `A`s fill `buf`
- 9th character `B`
- `'B'` = `0x42` = `01000010`
- Bit 1 flips → Pin 9 → LED 2

---

### Experiment 4: Precision Targeting (Trigger LED 3)
**Input**
```
AAAAAAAAD
```
- Result: **LED 3 ON**

**Why**
- `'D'` = `0x44` = `01000100`
- Bit 2 flips → Pin 10 → LED 3

---

### Experiment 5: Total Corruption
**Input**
```
AAAAAAAAG
```
- Result: **All LEDs ON**

**Why**
- `'G'` = `0x47` = `01000111`
- Bits 0, 1, and 2 all set

---

## 🛡 Mitigation: How to Fix It

Enable bounds checking:

```cpp
#define SAFE_COPY 1
```

Re-upload the code and try the overflow input again.

**Result**
- Writes stop when buffer is full
- `flags` remains unchanged
- LEDs stay **OFF**

---

## 📝 Serial Monitor Output (Verbose Mode)

The Serial Monitor prints a detailed memory trace:

```text
[Before copy]
Packet bytes (9):
  +0: 0x00 (00000000)  <-- buf[0]
  ...
  +8: 0x00 (00000000)  <-- flags

[Copy trace]
  i=8  char='B'  byte=0x42  bits=01000010
  -> OVERFLOW wrote to flags

[After copy]
flags hex: 0x42
flags bits: 01000010
```

This shows **exactly where** the overflow occurs.

---

## 📜 License

Open Source / Educational Use

---

## Final Note

If you understand **why the LEDs turn on**,  
you understand **buffer overflows** at a fundamental level.
