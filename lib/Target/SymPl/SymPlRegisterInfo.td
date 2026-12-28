//===-- SymPlRegisterInfo.td - SymPl Register Definitions ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// General Purpose Registers
// Encoding matches the ISA specification (4-bit encoding)
let Namespace = "SymPl" in {
  def ZR    : Register<"zr">,    DwarfRegNum<[0]> { let HWEncoding = 0; }  // 0000 - Hard zero, reads as 0, writes ignored
  def R1    : Register<"r1">,    DwarfRegNum<[1]> { let HWEncoding = 1; }  // 0001
  def R2    : Register<"r2">,    DwarfRegNum<[2]> { let HWEncoding = 2; }  // 0010
  def R3    : Register<"r3">,    DwarfRegNum<[3]> { let HWEncoding = 3; }  // 0011
  def R4    : Register<"r4">,    DwarfRegNum<[4]> { let HWEncoding = 4; }  // 0100
  def R5    : Register<"r5">,    DwarfRegNum<[5]> { let HWEncoding = 5; }  // 0101
  def R6    : Register<"r6">,    DwarfRegNum<[6]> { let HWEncoding = 6; }  // 0110
  def R7    : Register<"r7">,    DwarfRegNum<[7]> { let HWEncoding = 7; }  // 0111
  def R8    : Register<"r8">,    DwarfRegNum<[8]> { let HWEncoding = 8; }  // 1000
  def R9    : Register<"r9">,    DwarfRegNum<[9]> { let HWEncoding = 9; }  // 1001
  def R10   : Register<"r10">,   DwarfRegNum<[10]> { let HWEncoding = 10; } // 1010
  def R11   : Register<"r11">,   DwarfRegNum<[11]> { let HWEncoding = 11; } // 1011
  def R12   : Register<"r12">,   DwarfRegNum<[12]> { let HWEncoding = 12; } // 1100
  def R13   : Register<"r13">,   DwarfRegNum<[13]> { let HWEncoding = 13; } // 1101
  def SP    : Register<"sp">,    DwarfRegNum<[14]> { let HWEncoding = 14; } // 1110 - Reserved for FrameLowering
  def FLAGS : Register<"flags">, DwarfRegNum<[15]> { let HWEncoding = 15; } // 1111 - Flags register, written by cmp and ALU instructions, read by conditional jumps
}

// CSR registers are NOT defined as TableGen registers.
// They are accessed via csrr/csrw instructions with 4-bit immediate indices.
// CSR iflags = 0x0, iarg0 = 0x1 (as defined in the ISA)

// Register Classes
// Only R1-R13 are allocatable by the register allocator
def GPR : RegisterClass<"SymPl", [i32], 32,
          (add R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, R13)> {
}

// GPR with ZR included (for instructions that can use ZR as destination)
def GPRWithZR : RegisterClass<"SymPl", [i32], 32,
                 (add ZR, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, R13)> {
}

// GPR with SP included (for instructions that can use SP as operand)
def GPRWithSP : RegisterClass<"SymPl", [i32], 32,
                 (add R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, R13, SP)> {
}
