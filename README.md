# AsmBox - 16-bit Register Machine

Command-line simulator that emulates 16-bit CPU registers and basic assembly instructions, designed to simplify learning register operations in Assembly.

## Features

- 5 registers: `R0–R3`, `AC`, and overflow flag  
- Arithmetic: `add`, `sub`, `neg`  
- Logic: `and`, `or`, `xor`  
- Bit shifts: `shl`, `shr`  
- Data movement: `mov`, `mova`, `load`, `clear`, `display`, `halt`  
- Manual parsing of input (no string library functions)

## Build & Run

```bash
make asmbox
./asmbox
```

## Example

```bash
> load R1 -34
> load R2 0x3AB
> add R1 R2
> display
    bin--------------    hex---    dec---    overflow: 0
R0: 0000000000000000     0x0000    0
R1: 1111111111011110     0xFFDE    -34
R2: 0000001110101011     0x03AB    939
R3: 0000000000000000     0x0000    0
AC: 0000001110000001     0x0381    905
> halt
```

## Outcomes

- **systems programming**
- **bitwise arithmetic**
- **manual string parsing**
- **modular program design**
