
# Embedded Systems & Security Engineering

A collection of practical engineering projects exploring embedded software development, microcontroller architecture, firmware security, cryptography, and hardware–software integration.

The focus is on low-level programming, ARM-based embedded systems, processor-level behaviour, and the development and analysis of secure embedded software.

## Technical Areas

- Embedded C Programming
- ARM Cortex-M Microcontrollers
- GPIO and Peripheral Programming
- Interrupts and Real-Time Timing
- Memory Organisation and Protection
- Firmware Security and Vulnerability Analysis
- Cryptography and Secure Software
- Hardware–Software Integration

## Projects

### 01 — Morse Time

**Status:** Completed

**Focus:** Embedded C, Microcontroller Programming, GPIO and Timing

Implementation of a Morse code communication system using the Infineon XMC4500 Relax Lite Kit.

**Part A — Continuous Morse Transmission**
- Transmission of "I CAN MORSE" using an LED.
- Morse code encoding according to ITU standards.
- SysTick-based timing and GPIO control.
- Configurable dot, dash and spacing durations.

**Part B — Button-Controlled Morse Transmission**
- Button-triggered Morse message transmission.
- Software button debouncing and edge detection.
- Measurement of time intervals between button presses.
- Millisecond timekeeping using SysTick.
- Handling of simultaneous button events.

**Hardware:** Infineon XMC4500 Relax Lite Kit  
**Processor:** ARM Cortex-M4  
**Language:** C

Project directory: [`01-Morse-Time/`](01-Morse-Time/)

---

### 02 — Embedded Firmware Security

**Status:** In Progress

**Focus:** Memory Safety, Firmware Security and Cryptography

Practical investigation of embedded firmware vulnerabilities, protection mechanisms and cryptographic software on the XMC4500 platform.

**Topics covered by the assignment:**
- Stack-based buffer overflows and code injection.
- Memory Protection Unit (MPU).
- Compiler-based stack protection.
- Firmware vulnerability analysis.
- Cryptographic implementation using libsodium.
- Secure message processing and random number generation.

**Hardware:** Infineon XMC4500  
**Processor:** ARM Cortex-M4  
**Language:** C

Project directory: `02-Embedded-Firmware-Security/` (to be added).

---

## Development Environment

- Ubuntu Linux / WSL2
- ARM GNU Toolchain
- Infineon XMC Peripheral Library
- GNU Make
- Git and GitHub
- Embedded debugging tools

## Repository Structure

```text
Embedded-Systems-Security-Engineering/
│
├── README.md
├── .gitignore
│
├── 01-Morse-Time/
│   ├── PartA/
│   └── PartB/
│
└── 02-Embedded-Firmware-Security/
    ├── PartA/
    ├── PartB/
    └── PartC/
```

*The second project directory will be added as development progresses.*

## About

This repository documents practical work in embedded systems and security engineering, with an emphasis on understanding processor-level behaviour, developing reliable embedded software, and analysing security mechanisms in resource-constrained systems.
