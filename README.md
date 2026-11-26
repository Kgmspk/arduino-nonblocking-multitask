# Task 02: Timers and Non-Blocking Code

An embedded systems implementation on the **Arduino Uno R3** that rewrites the main execution loop to eliminate blocking `delay()` calls. Using a combination of **ATmega328P Hardware Timer1 interrupts** and **non-blocking `millis()` software timers**, the system drives three LEDs and a piezo buzzer melody concurrently at four independent rates.

---

## Repository Structure

```text
embedded-task02-nonblocking-loop/
├── project_ar_2.ino      # Non-blocking Arduino sketch (Timer1 ISR + millis() scheduling)
└── README.md        # Architecture overview, wiring guide, and design rationale
