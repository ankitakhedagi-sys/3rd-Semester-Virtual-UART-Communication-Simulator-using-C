# Virtual UART Communication Simulator using C

A hardware-independent UART communication simulator written in C. The project demonstrates the basic structure of serial communication without requiring physical UART hardware.

## Features
- TX and RX buffers
- UART frame generation
- Start and stop bits
- Configurable data bits
- Parity selection
- Bitwise operations
- Simulated transmission and reception

## Concepts Demonstrated
- UART serial communication
- Pointers
- Structures
- Arrays
- Functions
- Circular-style buffers
- Bitwise operations
- Data framing

## Build and Run

```bash
gcc virtual_uart_simulator.c -o virtual_uart
./virtual_uart
```

## UART Frame
The simulator represents a basic UART frame as:

`START + DATA + PARITY + STOP`

The default configuration uses 8 data bits, no parity, and 1 stop bit.

## Author
Ankita Malleshi Khedagi 

