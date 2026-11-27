# Embedded Systems & Security Engineering

A collection of practical engineering projects exploring embedded software development, microcontroller architecture, firmware security, cryptography, and hardware–software integration.

The projects focus on low-level programming, ARM-based embedded systems, software security mechanisms, and the interaction between hardware and software.

## Technical Areas

- Embedded C Programming
- ARM Cortex-M Microcontrollers
- GPIO, Interrupts and Peripheral Programming
- Real-Time Systems and Timing
- Memory Organisation and Protection
- Firmware Security and Software Exploitation
- Cryptography and Secure Software
- Trusted Computing and Hardware Security
- Hardware–Software Integration

## Projects

### 01. Morse Time

**Focus:** Embedded C, Microcontroller Programming, Timing and GPIO

Implementation of a Morse code communication system on the Infineon XMC4500 Relax Lite Kit.

**Key topics:**
- ARM Cortex-M4 programming
- GPIO configuration and LED control
- SysTick-based millisecond timing
- Morse code encoding according to ITU standards
- Button input handling and software debouncing
- Event detection and timing measurements

**Hardware:** Infineon XMC4500 Relax Lite Kit  
**Language:** C

### 02. Embedded Firmware Security

**Focus:** Memory Safety, Software Exploitation and Cryptography

Practical investigation of firmware vulnerabilities and embedded software security mechanisms on the XMC4500 platform.

**Planned topics:**
- Stack-based buffer overflows and code injection
- Memory Protection Unit (MPU)
- Compiler-based stack protection
- Firmware vulnerability analysis
- Cryptographic implementation using libsodium
- Secure message processing and cryptographic random number generation

**Hardware:** Infineon XMC4500  
**Language:** C

*Project currently in progress.*

## Development Environment

- Ubuntu Linux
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
│
├── 01-Morse-Time/
│
└── 02-Embedded-Firmware-Security/
```

## About

This repository documents practical work in embedded systems and security engineering, with an emphasis on understanding processor-level behaviour, developing reliable embedded software, and analysing security mechanisms in resource-constrained systems.

Additional projects will be added as development progresses.
