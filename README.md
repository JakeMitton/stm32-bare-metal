# stm32-bare-metal

A collection of drivers written in register-level C for the STM32F446RE without the use of ST's HAL, along with projects using these drivers.

## Hardware
- Board: NUCLEO-F446RE
- References: RM0390, PM0214

## Repository layout
- `core/` — Contains chip-specific code including startup files and interrupt handlers.
- `projects/` — Contains projects utilizing the drivers written in the drivers directory.
- `drivers/` — Coming soon

## Drivers
The planned order of the drivers to be written is as follows.
- [ ] USART
- [ ] SPI
- [ ] I2C
- [ ] CAN

## Requirements
- Arm GNU Toolchain 15.3.Rel1 (tested with arm-none-eabi-gcc version 15.3.1 20260627)
- GNU make
- st-flash (tested with v1.8.0)

## Build and flash
```sh
cd projects/blink
make
make flash
```

To add a new project add a new directory in projects/ and place a copy of the Makefile from blink in the new directory. The Makefile takes the target name from the directory name. Add any drivers used in the project to a DRIVERS list in the Makefile. 

## License
MIT, see `LICENSE`.
