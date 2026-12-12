# Yach ISA Reference
Version: 1.0

## 1. Architecture

| Property | Value |
|---|---|
| Instruction width | 64 bits |
| Instruction alignment | 8 bytes |
| General registers | 64 × 32-bit |
| Floating-point registers | 32 × 32-bit |
| Address width | 32-bit |
| Integer width | 32-bit |
| Floating-point format | IEEE 754 binary32 |
| Memory model | Load/store |
| Endianness | Little-endian |
| Execution | Conditional |

All instructions occupy exactly one 64-bit instruction word.

## 2. Registers

### General-purpose registers

- R0-R12: General-purpose registers.
- R13 (SP): Stack pointer.
- R14 (LR): Link register.
- R15 (PC): Program counter.
- R16-R63: General-purpose registers.

All general-purpose registers are 32-bit.

### Floating-point registers

- F0-F31: 32-bit floating-point registers.

### Special registers

- CPSR: Current program status register.

CPSR flags:

| Flag | Meaning |
|---|---|
| N | Negative |
| Z | Zero |
| C | Carry / No borrow |
| V | Signed overflow |
| Q | Sticky saturation |

CPSR is not part of the general-purpose register file.

## 3. Condition Codes

The condition field uses ARM-compatible condition encodings.

| Value | Condition | Evaluation |
|---|---|---|
| 0x0 | EQ | Z == 1 |
| 0x1 | NE | Z == 0 |
| 0x2 | CS / HS | C == 1 |
| 0x3 | CC / LO | C == 0 |
| 0x4 | MI | N == 1 |
| 0x5 | PL | N == 0 |
| 0x6 | VS | V == 1 |
| 0x7 | VC | V == 0 |
| 0x8 | HI | C == 1 && Z == 0 |
| 0x9 | LS | C == 0 || Z == 1 |
| 0xA | GE | N == V |
| 0xB | LT | N != V |
| 0xC | GT | Z == 0 && N == V |
| 0xD | LE | Z == 1 || N != V |
| 0xE | AL | Always |
| 0xF | Reserved | Undefined |

If a condition fails, the instruction does not execute and architectural state remains unchanged.

## 4. Instruction Encoding

All instructions use a 64-bit encoding.

### Common fields

| Bits | Width | Field |
|---|---:|---|
| 63-60 | 4 | COND |
| 59-56 | 4 | FMT |
| 55-48 | 8 | OPCODE |
| 47-42 | 6 | RD |
| 41-36 | 6 | RN |
| 35-30 | 6 | RM |
| 29-24 | 6 | AUX |
| 23-0 | 24 | IMM |

Unused fields must be zero.

### Instruction formats

| FMT | Name | Description |
|---|---|---|
| 0x0 | SYS | System instructions |
| 0x1 | REG | Register operands |
| 0x2 | IMM | Immediate operands |
| 0x3 | MEM | Memory operations |
| 0x4 | BR | Branch operations |
| 0x5 | FP | Floating-point operations |
| 0x6 | MULT | Multiply operations |
| 0x7 | SHIFT | Shift operations |
| 0x8-0xF | Reserved | Future extensions |

### REG

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | RD |
| 41-36 | RN |
| 35-30 | RM |
| 29-24 | AUX |
| 23-0 | Reserved |

AUX bit 0 is S (update CPSR flags).
All other AUX bits are reserved.

### IMM

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | RD |
| 41-36 | RN |
| 35-30 | Reserved |
| 29-24 | AUX |
| 23-0 | IMM |

AUX bit 0 is S.
The immediate is sign-extended for arithmetic and zero-extended for logical operations.

### MEM

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | RD |
| 41-36 | RN |
| 35-30 | RM |
| 29-24 | AUX |
| 23-0 | IMM |

AUX:

| Bit | Meaning |
|---|---|
| 0 | Negative offset |
| 1 | Register offset |
| 2 | Writeback |
| 3 | Post-indexed addressing |
| 4-5 | Reserved |

The effective address is calculated using RN and either RM or IMM.

- Register offset: RM contains the offset.
- Immediate offset: IMM contains the offset.
- Negative offset: Offset is subtracted.
- Writeback: Updated address is written to RN.
- Post-indexed: Access RN before applying the offset.

### BR

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | Reserved |
| 41-36 | RN |
| 35-24 | Reserved |
| 23-0 | IMM |

Immediate branches use a signed 24-bit PC-relative offset in instruction units.

Target = CurrentPC + 8 + (SignExtend(IMM) * 8)

Register branches use the address stored in RN.

### FP

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | RD |
| 41-36 | RN |
| 35-30 | RM |
| 29-24 | Reserved |
| 23-0 | Reserved |

RD, RN and RM refer to F0-F31.
Only register indices 0-31 are valid.

### MULT

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | RD |
| 41-36 | RN |
| 35-30 | RM |
| 29-24 | RA |
| 23-0 | Reserved |

RA is the accumulate/high-result register, depending on the instruction.

### SHIFT

| Bits | Field |
|---|---|
| 63-60 | COND |
| 59-56 | FMT |
| 55-48 | OPCODE |
| 47-42 | RD |
| 41-36 | RN |
| 35-30 | Reserved |
| 29-24 | Reserved |
| 23-0 | IMM |

IMM is an unsigned shift amount from 0-31.

## 5. Opcode Table

| Opcode | Instruction | Format |
|---|---|---|
| 0x00 | NOP | SYS |
| 0x01 | WFI | SYS |
| 0x02 | SVC | SYS |
| 0x03 | BKPT | SYS |
| 0x04 | MRS | SYS |
| 0x05 | MSR | SYS |
| 0x10 | MOV | REG / IMM |
| 0x11 | CLZ | REG |
| 0x12 | AND | REG / IMM |
| 0x13 | ORR | REG / IMM |
| 0x14 | XOR | REG / IMM |
| 0x15 | NOT | REG |
| 0x20 | IADD | REG / IMM |
| 0x21 | IADC | REG / IMM |
| 0x22 | ISUB | REG / IMM |
| 0x23 | ISBC | REG / IMM |
| 0x24 | IMUL | MULT |
| 0x25 | ISDIV | REG |
| 0x26 | IUDIV | REG |
| 0x27 | IMULL | MULT |
| 0x28 | IUMULL | MULT |
| 0x30 | CMP | REG / IMM |
| 0x31 | CMN | REG / IMM |
| 0x32 | TEST | REG / IMM |
| 0x40 | B | BR |
| 0x50 | LDR | MEM |
| 0x51 | LDRB | MEM |
| 0x52 | LDRH | MEM |
| 0x53 | STR | MEM |
| 0x54 | STRB | MEM |
| 0x55 | STRH | MEM |
| 0x56 | LDREX | MEM |
| 0x57 | STREX | MEM |
| 0x58 | CLREX | SYS |
| 0x60 | FADD | FP |
| 0x61 | FSUB | FP |
| 0x62 | FMUL | FP |
| 0x63 | FDIV | FP |
| 0x64 | FSQRT | FP |
| 0x65 | FCMP | FP |
| 0x66 | FCVT | FP |
| 0x67 | FCVTU | FP |
| 0x70 | LSL | SHIFT |
| 0x71 | LSR | SHIFT |
| 0x72 | ASR | SHIFT |
| 0x73 | ROR | SHIFT |

## 6. Instruction Semantics

### System

- NOP: No operation.
- WFI: Wait for interrupt. IMM = 0 means wait indefinitely.
- SVC: Raise a system-call exception.
- BKPT: Raise a breakpoint exception.
- MRS: Read CPSR into RD.
- MSR: Write CPSR from RN or IMM.
- CLREX: Clear the exclusive reservation.

### Branch

- B: Branch to RN or a PC-relative immediate target.

### Memory

- LDR: Load 32 bits.
- LDRB: Load 8 bits, zero-extended.
- LDRH: Load 16 bits, zero-extended.
- STR: Store 32 bits.
- STRB: Store 8 bits.
- STRH: Store 16 bits.
- LDREX: Load exclusively and establish a reservation.
- STREX: Store exclusively and write success/failure status to RD.

### Data processing

- MOV: Copy RN or IMM to RD.
- CLZ: Count leading zero bits in RN.
- AND: Bitwise AND.
- ORR: Bitwise OR.
- XOR: Bitwise XOR.
- NOT: Bitwise NOT.

### Integer arithmetic

- IADD: RN + Operand2.
- IADC: RN + Operand2 + C.
- ISUB: RN - Operand2.
- ISBC: RN - Operand2 - (1-C).
- IMUL: Signed/unsigned low 32-bit multiplication.
- ISDIV: Signed division.
- IUDIV: Unsigned division.
- IMULL: Signed 64-bit multiplication.
- IUMULL: Unsigned 64-bit multiplication.

### Comparison

- CMP: RN - Operand2, discard result, update flags.
- CMN: RN + Operand2, discard result, update flags.
- TEST: RN AND Operand2, discard result, update flags.

### Floating-point

All floating-point registers use IEEE 754 binary32.

- FADD: Addition.
- FSUB: Subtraction.
- FMUL: Multiplication.
- FDIV: Division.
- FSQRT: Square root.
- FCMP: Floating-point comparison.
- FCVT: Float to signed integer.
- FCVTU: Float to unsigned integer.

### Shifts

- LSL: Logical shift left.
- LSR: Logical shift right.
- ASR: Arithmetic shift right.
- ROR: Rotate right.

## 7. CPSR Updates

Instructions with S enabled update flags.

Arithmetic:
- N = Result bit 31.
- Z = Result == 0.
- C = Carry for addition, no-borrow for subtraction.
- V = Signed overflow.

Logical:
- N = Result bit 31.
- Z = Result == 0.
- C and V are preserved.

Instructions without S preserve CPSR flags.

Q is sticky and is only modified by explicitly defined saturation instructions.

CMP, CMN and TEST always update flags.

## 8. Decoder

Instruction decoding:

1. Fetch a 64-bit instruction.
2. Extract COND.
3. Evaluate the condition.
4. If false, skip execution.
5. Extract FMT and OPCODE.
6. Validate the format/opcode combination.
7. Decode operands according to FMT.
8. Validate register indices and reserved bits.
9. Execute the instruction.
10. Commit architectural state.

Invalid instructions raise an undefined-instruction exception.

## 9. Architectural Rules

- All general-purpose registers are 32-bit.
- All addresses are 32-bit.
- Instructions are 64-bit and aligned to 8 bytes.
- Branch immediates are signed 24-bit instruction offsets.
- Immediate arithmetic operands are signed 24-bit values.
- Logical immediates are unsigned 24-bit values.
- Word accesses require 4-byte alignment.
- Halfword accesses require 2-byte alignment.
- Invalid memory accesses raise exceptions.
- Division by zero raises an arithmetic exception.
- Reserved fields must be zero.
- Undefined instructions must not partially modify architectural state.
- Memory operations and register updates must obey precise exception semantics.

## 10. ARM Compatibility

Yach is ARM-inspired, not binary-compatible with ARM.

Compatible concepts:
- ARM condition codes.
- CPSR flag semantics.
- R0-R15 register conventions.
- SP, LR and PC conventions.
- Conditional execution.
- Load/store architecture.
- Familiar arithmetic and logical operations.

Not compatible:
- ARM instruction encoding.
- Thumb instruction encoding.
- ARM executable binaries.
- ARM system register encoding.
- NEON instructions.
