# Vehicle Fault Detection and Logging

A dual-ATmega32 coursework prototype for proximity and temperature monitoring, fault logging and operator interaction.

- [Control ECU](control-ecu/) reads an ultrasonic sensor and an LM35, logs threshold events to external EEPROM over TWI, and communicates over UART.
- [HMI ECU](hmi-ecu/) provides keypad input and LCD feedback.
- [Simulation](simulation/) contains the Proteus schematic. [Demo](demo/) contains the submitted recording.

## Build and simulate

Build the two firmware applications independently with AVR-GCC and AVR Libc. The example uses 8 MHz. Check the Proteus schematic and match `F_CPU` to each simulated MCU before running.

```sh
avr-gcc -mmcu=atmega32 -DF_CPU=8000000UL -Os control-ecu/*.c -o control-ecu.elf
avr-gcc -mmcu=atmega32 -DF_CPU=8000000UL -Os hmi-ecu/*.c -o hmi-ecu.elf
```

Load each ELF into its corresponding MCU in Proteus. This coursework prototype uses simulated thresholds and is intended for demonstration.
