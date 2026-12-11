#pragma once

enum { OperandRegister, OperandImmediate, OperandMemory };

/*
  Registers:
    R0..R63: Registers
    Sp (R13): Stack pointer
    Lr (R14): Link register (return address)
    Pc (R15): Program counter
    Cpsr (R32): Current program status register

  Cpsr:
    N: Negative (Result's most significant bit is 1)
    Z: Zero (Result is zero)
    C: Carry (Addition carry/No borrow on subtraction)
    V: Overflow (Signed arithmetic overflow)
    Q: Saturation (Sticky saturation flag)

  Operands:
    Rd: Destination register
    Rn: First source register
    Rm: Second source register
    Ra: Accumulate register
    Rd: Floating-point destination register
    Rn: First floating-point source register
    Rm: Second floating-point source register
    Imm: Immediate value
    Mem: Memory address

    Operand suffixes:
      Lo: Low ralue
      Hi: High value

  Instruction suffixes:
    S: Update Cpsr flags
    EQ: Z == 1 (Equal)
    NE: Z == 0 (Not equal)
    CS/HS: C == 1 (Carry set / Unsigned higher or same)
    CC/LO: C == 0 (Carry clear / Unsigned lower)
    MI: N == 1 (Minus)
    PL: N == 0 (Plus)
    VS: V == 1 (Overflow)
    VC: V == 0 (No overflow)
    HI: C == 1 && Z == 0 (Unsigned higher)
    LS: C == 0 || Z == 1 (Unsigned lower or same)
    GE: N == V (Signed greater or equal)
    LT: N != V (Signed less)
    GT: Z == 0 && N == V (Signed greater)
    LE: Z == 1 || N != V (Signed less or equal)
    AL: Always execute

  System:
    nop (No operation)
    wfi Imm (Wait for interrupt, 0 = infinite)
    svc Rn|Imm (System call)
    bkpt Rn|Imm (Breakpoint)
    csy (Cache synchronization)
    mrs Rd, Cpsr (Read Cpsr)
    msr Cpsr, Rn|Imm (Write Cpsr)

  Branch:
    b Rn|Mem (Branch to address)

  Load:
    ldr Rd, Mem (Load 32-bit word)
    ldrb Rd, Mem (Load 8-bit byte)
    ldrh Rd, Mem (Load 16-bit halfword)
    ldrd Rd, Mem (Load 64-bit doubleword)

  Store:
    str Rn, Mem (Store 32-bit word)
    strb Rn, Mem (Store 8-bit byte)
    strh Rn, Mem (Store 16-bit halfword)
    strd Rn, Mem (Store 64-bit doubleword)

  Exclusive memory:
    ldrex Rd, Mem (Exclusive load)
    strex Rd, Rn, Mem (Exclusive store, Rd = status)
    clrex (Clear exclusive reservation)

  Data procressing:
    mov Rd, Rn|Imm (Copy value)
    clz Rd, Rn (Count leading zeros)

    Integer Arithmetic:
      iadd Rd, Rn, Rm|Imm (Add)
      iadc Rd, Rn, Rm|Imm (Add with carry)
      isub Rd, Rn, Rm|Imm (Subtract)
      isbc Rd, Rn, Rm|Imm (Subtract with borrow)
      imul Rd, Rn, Rm|Imm (32-bit Multiply)
      isdiv Rd, Rn, Rm|Imm (Signed division)
      iudiv Rd, Rn, Rm|Imm (Unsigned division)
      imull RdLo, RdHi, Rn, Rm (Signed 64-bit multiply)
      iumull RdLo, RdHi, Rn, Rm (Unsigned 64-bit multiply)
      icvt Rd, Rn (Signed integer to float)
      iucvt Rd, Rn (Unsigned integer to float)

    Floating-point Arithmetic:
      Single precision, 32-bit

      fadd Rd, Rn, Rm (Floating-point addition)
      fsub Rd, Rn, Rm (Floating-point subtraction)
      fmul Rd, Rn, Rm (Floating-point multiplication)
      fdiv Rd, Rn, Rm (Floating-point division)
      fsqrt Rd, Rn (Floating-point square root)
      fneg Rd, Rn (Floating-point negation)
      fcmp Rn, Rm (Floating-point comparison)
      fcvt Rd, Rn (Float to signed integer)
      fcvtu Rd, Rn (Float to unsigned integer)

    Comparison and logic:
      cmp Rn, Rm|Imm (Compare, Rn - operand, update flags)
      cmn Rn, Rm|Imm (Compare negative, Rn + operand, update flags)
      test Rn, Rm|Imm (Bitwise AND, discard result, update flags)
      and Rd, Rn, Rm|Imm (Bitwise AND)
      orr Rd, Rn, Rm|Imm (Bitwise OR)
      xor Rd, Rn, Rm|Imm (Bitwise XOR)
      not Rd, Rn (Bitwise NOT)

    Shifts and rotations:
      lsl Rd, Rn, Imm (Logical shift left)
      lsr Rd, Rn, Imm (Logical shift right)
      asr Rd, Rn, Imm (Arithmetic shift right)
      rol Rd, Rn, Imm (Rotate left)
      ror Rd, Rn, Imm (Rotate right)
      rrx Rd, Rn (Rotate right through carry)
*/

extern InstructionSpecType *InstructionSpec;
