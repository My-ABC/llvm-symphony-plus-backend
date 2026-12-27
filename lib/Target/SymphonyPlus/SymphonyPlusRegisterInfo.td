//===-- SymphonyPlusRegisterInfo.td - SymphonyPlus Register Definitions ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// General Purpose Registers
// Encoding matches the ISA specification (4-bit encoding)
let Namespace = "SymphonyPlus" in {
  def ZR    : Register<"zr">,    DwarfRegNum<0>;  // 0000
  def R1    : Register<"r1">,    DwarfRegNum<1>;  // 0001
  def R2    : Register<"r2">,    DwarfRegNum<2>;  // 0010
  def R3    : Register<"r3">,    DwarfRegNum<3>;  // 0011
  def R4    : Register<"r4">,    DwarfRegNum<4>;  // 0100
  def R5    : Register<"r5">,    DwarfRegNum<5>;  // 0101
  def R6    : Register<"r6">,    DwarfRegNum<6>;  // 0110
  def R7    : Register<"r7">,    DwarfRegNum<7>;  // 0111
  def R8    : Register<"r8">,    DwarfRegNum<8>;  // 1000
  def R9    : Register<"r9">,    DwarfRegNum<9>;  // 1001
  def R10   : Register<"r10">,   DwarfRegNum<10>; // 1010
  def R11   : Register<"r11">,   DwarfRegNum<11>; // 1011
  def R12   : Register<"r12">,   DwarfRegNum<12>; // 1100
  def SP    : Register<"sp">,    DwarfRegNum<13>; // 1110
  def FLAGS : Register<"flags">, DwarfRegNum<14>; // 1111
}

// CSR Registers (with Mode=101, I=1)
def IFLAGS : Register<"iflags">, DwarfRegNum<15>;
def IARG0  : Register<"iarg0">,  DwarfRegNum<16>;

// Register Classes
def GPR : RegisterClass<"SymphonyPlus", [i32], 32,
          (add R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, SP)> {
  let RegClassKind = "GPRRegClass";
}

def GPRWithZR : RegisterClass<"SymphonyPlus", [i32], 32,
                 (add ZR, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, SP)> {
  let RegClassKind = "GPRRegClass";
}

def CSR : RegisterClass<"SymphonyPlus", [i32], 32,
          (add IFLAGS, IARG0)> {
  let RegClassKind = "CSRRegClass";
}
