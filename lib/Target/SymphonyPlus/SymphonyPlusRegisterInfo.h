//===-- SymphonyPlusRegisterInfo.h - SymphonyPlus Register Info ----------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSREGISTERINFO_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSREGISTERINFO_H

#include "llvm/CodeGen/TargetRegisterInfo.h"

#define GET_REGINFO_HEADER
#include "SymphonyPlusGenRegisterInfo.inc"

namespace llvm {

struct SymphonyPlusRegisterInfo : public SymphonyPlusGenRegisterInfo {
  SymphonyPlusRegisterInfo();

  const uint32_t *getCallPreservedMask(const MachineFunction &MF,
                                       CallingConv::ID CC) const override;

  BitVector getReservedRegs(const MachineFunction &MF) const override;

  bool requiresRegisterScavenging(const MachineFunction &MF) const override {
    return true;
  }

  bool trackLivenessAfterRegAlloc(const MachineFunction &MF) const override {
    return true;
  }

  void eliminateFrameIndex(MachineBasicBlock::iterator MI, int SPAdj,
                           unsigned FIOperandNum,
                           RegScavenger *RS) const override;

  Register getFrameRegister(const MachineFunction &MF) const override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSREGISTERINFO_H
