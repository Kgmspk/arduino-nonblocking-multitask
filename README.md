# Task 02: Timers and Non-Blocking Code

An embedded systems implementation on the **Arduino Uno R3** that rewrites the main execution loop to eliminate blocking `delay()` calls. Using a combination of **ATmega328P Hardware Timer1 interrupts** and **non-blocking `millis()` software timers**, the system drives three LEDs and a piezo buzzer melody concurrently at four completely independent rates without timing drift.

---

## Objective

- **Eliminate Blocking Calls (`delay()`):** Prevent the microcontroller from stalling so concurrent tasks remain responsive and accurate on every CPU cycle.
- **Combine Hardware Interrupts & Software Timers:** Use an ATmega328P hardware timer interrupt (`TIMER1_COMPA_vect`) alongside cooperative `millis()` timestamp comparisons.
- **Multi-Rate Concurrent Execution:** Operate four separate hardware outputs simultaneously on distinct, non-multiple schedules (`200 ms`, `350 ms`, `500 ms`, and `1000 ms`).

---

## Hardware & Circuit Connections

| Component | Arduino Uno Pin | Wiring & Notes |
| :--- | :--- | :--- |
| **Red LED** | `D4` | Anode (`+`) via `220Ω` resistor to `D4`, cathode (`-`) to `GND` (driven by Hardware Timer1 ISR) |
| **Yellow / Blue LED** | `D5` | Anode (`+`) via `220Ω` resistor to `D5`, cathode (`-`) to `GND` (driven by `millis()`) |
| **Green LED** | `D6` | Anode (`+`) via `220Ω` resistor to `D6`, cathode (`-`) to `GND` (driven by `millis()`) |
| **Piezo Buzzer** | `D8` | Positive (`+`) to `D8`, negative (`-`) to `GND` (driven by non-blocking `tone()` + `millis()`) |

> **Breadboard Grounding Note:** On full-size 830-point breadboards, the side power and ground rails are split in the middle. A jumper wire bridges the top and bottom halves of the `-` rail so that all three LED cathodes and the buzzer share a continuous common ground with the Arduino `GND` pin.

---

## Detailed Working & Timing Architecture

| Task | Pin | Interval | Timing Mechanism | Role in System |
| :--- | :--- | :--- | :--- | :--- |
| **Red LED** | `D4` | `500 ms` (2 Hz) | Hardware Timer1 (`TIMER1_COMPA_vect`) | Deterministic hardware-level clock pulse |
| **Yellow / Blue LED** | `D5` | `200 ms` (5 Hz) | Software Timer (`millis()`) | High-frequency visual heartbeat |
| **Green LED** | `D6` | `1000 ms` (1 Hz) | Software Timer (`millis()`) | Low-frequency 1-second reference blink |
| **Piezo Buzzer** | `D8` | `350 ms / note` | Software Timer (`millis()`) + `tone()` | Non-blocking 4-note arpeggio (`C5 → E5 → G5 → C6`) + rest |

### 1. How Cooperative `millis()` Scheduling Works
Instead of freezing the processor with `delay()`, `loop()` runs continuously at full clock speed (16 MHz) and polls the system clock (`millis()`, which returns milliseconds since boot):
- Each task stores its own `previousMillis` timestamp and target `interval`.
- On every iteration of `loop()`, the code checks `if (currentMillis - previousMillis >= interval)`.
- When a task's interval has elapsed, it updates its timestamp, toggles its output pin (or advances the musical note), and immediately hands control back to `loop()` so the remaining tasks are checked without delay.
- Using unsigned subtraction (`currentMillis - previousMillis`) also prevents timing bugs when the `millis()` counter overflows after ~49.7 days.

### 2. How Hardware Timer1 Interrupt (`CTC` Mode) Works
To demonstrate true hardware-level timing independent of `loop()`, the Red LED (`D4`) is driven by the ATmega328P's 16-bit **Timer1** peripheral in **Clear Timer on Compare Match (CTC)** mode:
- **Clock & Prescaler:** The 16 MHz system clock is divided by a **1024 prescaler** (`CS12` and `CS10` bits set in `TCCR1B`), producing a timer tick rate of `15,625 Hz` (one tick every `64 µs`).
- **Compare Match Register (`OCR1A`):** Setting `OCR1A = 7812` triggers a hardware interrupt every `7,813` ticks (`7813 × 64 µs ≈ 500 ms`).
- **Interrupt Service Routine (`ISR`):** Every `500 ms`, the CPU automatically pauses whatever it is doing in `loop()`, executes `ISR(TIMER1_COMPA_vect)` to flip `redState` (declared `volatile` so the compiler always reads its latest value from RAM), updates pin `D4`, and resumes `loop()` seamlessly.

### 3. How Non-Blocking Audio (`tone()`) Works
Standard Arduino buzzer melodies pass a duration argument (`tone(pin, freq, duration)`) followed by `delay()`, which locks the program until each note finishes. Here:
- `tone(buzzerPin, melody[currentNote])` starts generating a square wave on `D8` in the background using a hardware timer and returns immediately.
- Every `350 ms`, the `millis()` scheduler increments `currentNote` modulo `totalNotes`, cycling through `523 Hz` (C5), `659 Hz` (E5), `784 Hz` (G5), `1047 Hz` (C6), and calling `noTone(buzzerPin)` on index `0` to create a clean rhythmic rest before repeating.

---

## Why Non-Blocking Design Was Necessary

If this system had been written using `delay()`, blinking LEDs at `200 ms`, `500 ms`, and `1000 ms` while playing `350 ms` notes would require calculating least-common-multiple time slices and manually interleaving state transitions—making the code rigid, unreadable, and prone to cumulative timing drift. Separating each task onto its own `millis()` timer and offloading critical timing to `Timer1` keeps every output decoupled, easy to tune, and rock-solid in real time.

---

## How to Run

1. Wire the three LEDs (each in series with a `220Ω` resistor) and the buzzer to pins `D4`, `D5`, `D6`, and `D8` sharing a common `GND`.
2. Open `project_ar_2.ino` in the **Arduino IDE**.
3. Select **Tools → Board → Arduino Uno** and choose your active **COM Port**.
4. Click **Upload**. All three LEDs will blink out of phase at their respective rates while the buzzer plays its looping arpeggio simultaneously.
