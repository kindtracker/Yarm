#pragma once

typedef enum { OperandRegister, OperandImmediate, OperandMemory } OperandType;

typedef struct {
  OperandType Type;
  uint32_t Value;
} OperandSpecType;

typedef struct {
  uint8_t Opcode;
  uint16_t OperandCount;
  OperandSpecType Operands[4];
} InstructionSpecType;

/*
  Registers:
    R1..R64: General-purpose registers
    F1..F32: Floating-point registers
    Sp: Stack pointer
    Pc: Program counter
    Lr: Link register (return address)
    Cpsr: Current program status register

  CPSR:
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
    Fd: Floating-point destination register
    Fn: First floating-point source register
    Fm: Second floating-point source register
    Imm: Immediate value
    Addr: Memory address

  Instruction suffixes:
    S: Update CPSR flags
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
    b Addr (Branch to address)
    svc Imm (System call)
    bkpt Imm (Breakpoint)
    csy (Cache synchronization)

  Memory:
    ldr/ldrw Rd, Addr (Load 32-bit word)
    ldrb Rd, Addr (Load 8-bit byte)
    ldrh Rd, Addr (Load 16-bit halfword)
    ldrd Rd, Addr (Load 64-bit doubleword)
    str/strw Rn, Addr (Store 32-bit word)
    strb Rn, Addr (Store 8-bit byte)
    strh Rn, Addr (Store 16-bit halfword)
    strd Rn, Addr (Store 64-bit doubleword)

  Exclusive memory:
    ldrex Rd, Addr (Exclusive load)
    strex Rd, Rn, Addr (Exclusive store, Rd = status)
    clrex (Clear exclusive reservation)

  Atomic:
    swp Rd, Rn, Addr (Atomic 32-bit swap)
    swpb Rd, Rn, Addr (Atomic 8-bit swap)
    swph Rd, Rn, Addr (Atomic 16-bit swap)
    swpd Rd, Rn, Addr (Atomic 64-bit swap)

  Arithmetic:
    add Rd, Rn, Rm|Imm (Add)
    adc Rd, Rn, Rm|Imm (Add with carry)
    sub Rd, Rn, Rm|Imm (Subtract)
    sbc Rd, Rn, Rm|Imm (Subtract with borrow)
    mul Rd, Rn, Rm (Multiply)
    mla Rd, Rn, Rm, Ra (Multiply and accumulate)
    sdiv Rd, Rn, Rm (Signed division)
    udiv Rd, Rn, Rm (Unsigned division)
    neg Rd, Rn (Negate, 0 - Rn)

  Data procressing:
    mov Rd, Rn|Imm (Copy value)
    clz Rd, Rn (Count leading zeros)

  Saturating arithmetic:
    qadd Rd, Rn, Rm|Imm (Signed saturating addition)
    qsub Rd, Rn, Rm|Imm (Signed saturating subtraction)
    qdadd Rd, Rn, Rm (Saturating double Rm, then add Rn)
    qdsub Rd, Rn, Rm (Saturating double Rm, then subtract from Rn)

  Floating-point:
    fadd Fd, Fn, Fm (Floating-point addition)
    fsub Fd, Fn, Fm (Floating-point subtraction)
    fmul Fd, Fn, Fm (Floating-point multiplication)
    fdiv Fd, Fn, Fm (Floating-point division)
    fsqrt Fd, Fn (Floating-point square root)
    fabs Fd, Fn (Floating-point absolute value)
    fneg Fd, Fn (Floating-point negation)
    fmov Fd, Fn (Floating-point move)
    fcmp Fn, Fm (Floating-point comparison)
    fcvt Fd, Fn (Floating-point conversion)
    .s (Single precision, 32-bit)
    .d (Double precision, 64-bit)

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
