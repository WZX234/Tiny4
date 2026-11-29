# Tiny-4

A 4-bit computer built from 74-series TTL logic chips, SRAM, and ROM. Designed to explore deterministic control flow and minimal hardware architecture at the gate level.

## Specifications

| Item | Value |
| :--- | :--- |
| Data width | 4-bit |
| Instruction width | 8-bit fixed |
| Control unit | Hardwired (no microcode) |
| Registers | 2 general-purpose (R0, R1) |
| Bus architecture | Single-bus |
| Clock | 100 Hz |
| PCB | 15 × 15 cm, 2-layer |
| Chip count | ~62 (excluding passives) |

## Instruction Set

11 instructions, custom 8-bit encoding.

| Mnemonic | Operation | Notes |
| :--- | :--- | :--- |
| `ADD` | Rd = Rd + Rs | Sets ZF, CF |
| `ADC` | Rd = Rd + Rs + 1 | Sets ZF |
| `NAND` | Rd = !(Rd & Rs) | Sets ZF |
| `XOR` | Rd = Rd ^ Rs | Sets ZF |
| `LOAD` | Rd = RAM[Rs] | Memory read |
| `IN` | Rd = IO[Rs] | I/O read |
| `STORE` | RAM[Rs] = Rd | Memory write |
| `OUT` | IO[Rs] = Rd | I/O write |
| `JZ` | PC += (ZF) ? imm : 1 | 4-bit two's complement offset |
| `JC` | PC += (CF) ? imm : 1 | 4-bit two's complement offset |
| `LDI` | Rd = imm | 4-bit unsigned immediate |

## Hardware Notes

- **Clock and dead-time**: 8-stage clock division creates a dead zone during read/write transitions to avoid bus contention.
- **Power and signal integrity**: Both PCB layers are poured with GND. Stitching vias connect the ground planes. Power is routed as traces.
- **Bus**: Pull-down resistors keep the data bus from floating. Control signals are generated from hardwired logic and decoders.
- **Memory**: Asynchronous SRAM (e.g., 6116) with mutually exclusive read/write enable signals.

## Toolchain

- **Assembler**: Written in C. Supports macros, includes, symbol table, custom error reporting, and outputs `.bin`, `.hex`, and Logisim memory image formats.
- **Simulation**: Logic verified in Logisim-evolution. Basic increment-and-store loop test passes.

## Status

- [x] Instruction set defined
- [x] Logisim simulation verified
- [x] Assembler core implemented
- [ ] EDA schematic drawn
- [ ] PCB fabrication
- [ ] Hardware assembly and debugging

## License

Personal learning and experimental project. Feedback welcome.