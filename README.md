# Text-Based Calculator

A command-line 16-bit calculator built in C.  
Uses register-based operations similar to a simple CPU.

## Features

- 5 registers: `R0–R3`, `AC`, and overflow flag  
- Arithmetic: `add`, `sub`, `neg`  
- Logic: `and`, `or`, `xor`  
- Bit shifts: `shl`, `shr`  
- Data movement: `mov`, `mova`, `load`, `clear`, `display`, `halt`  
- Manual parsing of input (no string library functions)

## Build & Run

```bash
make calc
./calc
```

## Example

```bash
> load R1 -34
> load R2 0x3AB
> add R1 R2
> display
AC: 00000011 10000001  0381  897
```

## Outcomes

- **systems programming**
- **bitwise arithmetic**
- **manual string parsing**
- **modular program design**
