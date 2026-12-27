//===-- SymphonyPlusRegisterInfo.cpp - SymphonyPlus Register Info -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusRegisterInfo.h"
#include "SymphonyPlus.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"

#define GET_REGINFO_TARGET_DESC
#include "SymphonyPlusGenRegisterInfo.inc"

using namespace llvm;

SymphonyPlusRegisterInfo::SymphonyPlusRegisterInfo()
    : SymphonyPlusGenRegisterInfo(0) {}

const uint32_t *
SymphonyPlusRegisterInfo::getCallPreservedMask(const MachineFunction &MF,
                                               CallingConv::ID CC) const {
  // TODO: Define calling convention preserved registers
  static const uint32_t CalleeSavedRegMask[] = {
      0 // No callee-saved registers defined yet
  };
  return CalleeSavedRegMask;
}

BitVector SymphonyPlusRegisterInfo::getReservedRegs(
    const MachineFunction &MF) const {
  BitVector Reserved(getNumRegs());

  // ZR (0) - Hard zero register, always reserved
  Reserved.set(SymphonyPlus::ZR);

  // SP (14) - Stack pointer, reserved for FrameLowering
  Reserved.set(SymphonyPlus::SP);

  // FLAGS (15) - Flags register, written by cmp, read by conditional jumps
  Reserved.set(SymphonyPlus::FLAGS);

  return Reserved;
}

void SymphonyPlusRegisterInfo::eliminateFrameIndex(
    MachineBasicBlock::iterator MI, int SPAdj, unsigned FIOperandNum,
    RegScavenger *RS) const {
  // TODO: Implement frame index elimination for stack access
  llvm_unreachable("Frame index elimination not yet implemented");
}

Register
SymphonyPlusRegisterInfo::getFrameRegister(const MachineFunction &MF) const {
  return SymphonyPlus::SP;
}
