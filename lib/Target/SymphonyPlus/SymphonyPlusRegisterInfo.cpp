//===-- SymphonyPlusRegisterInfo.cpp - SymphonyPlus 寄存器信息 -------===//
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
  // TODO: 定义调用约定保留寄存器
  static const uint32_t CalleeSavedRegMask[] = {
      0 // 尚未定义被调用者保存的寄存器
  };
  return CalleeSavedRegMask;
}

BitVector SymphonyPlusRegisterInfo::getReservedRegs(
    const MachineFunction &MF) const {
  BitVector Reserved(getNumRegs());

  // ZR (0) - 硬零寄存器，始终保留
  Reserved.set(SymphonyPlus::ZR);

  // SP (14) - 栈指针，保留给 FrameLowering
  Reserved.set(SymphonyPlus::SP);

  // FLAGS (15) - 标志寄存器，由 cmp 写入，由条件跳转读取
  Reserved.set(SymphonyPlus::FLAGS);

  return Reserved;
}

void SymphonyPlusRegisterInfo::eliminateFrameIndex(
    MachineBasicBlock::iterator MI, int SPAdj, unsigned FIOperandNum,
    RegScavenger *RS) const {
  // TODO: 实现栈访问的帧索引消除
  llvm_unreachable("Frame index elimination not yet implemented");
}

Register
SymphonyPlusRegisterInfo::getFrameRegister(const MachineFunction &MF) const {
  return SymphonyPlus::SP;
}
