//===-- SymPlRegisterInfo.cpp - SymPl 寄存器信息 -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlRegisterInfo.h"
#include "SymPl.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"

#define GET_REGINFO_TARGET_DESC
#include "SymPlGenRegisterInfo.inc"

using namespace llvm;

SymPlRegisterInfo::SymPlRegisterInfo()
    : SymPlGenRegisterInfo(0) {}

const uint32_t *
SymPlRegisterInfo::getCallPreservedMask(const MachineFunction &MF,
                                               CallingConv::ID CC) const {
  // TODO: 定义调用约定保留寄存器
  static const uint32_t CalleeSavedRegMask[] = {
      0 // 尚未定义被调用者保存的寄存器
  };
  return CalleeSavedRegMask;
}

BitVector SymPlRegisterInfo::getReservedRegs(
    const MachineFunction &MF) const {
  BitVector Reserved(getNumRegs());

  // ZR (0) - 硬零寄存器，始终保留
  Reserved.set(SymPl::ZR);

  // SP (14) - 栈指针，保留给 FrameLowering
  Reserved.set(SymPl::SP);

  // FLAGS (15) - 标志寄存器，由 cmp 写入，由条件跳转读取
  Reserved.set(SymPl::FLAGS);

  return Reserved;
}

void SymPlRegisterInfo::eliminateFrameIndex(
    MachineBasicBlock::iterator MI, int SPAdj, unsigned FIOperandNum,
    RegScavenger *RS) const {
  // TODO: 实现栈访问的帧索引消除
  llvm_unreachable("Frame index elimination not yet implemented");
}

Register
SymPlRegisterInfo::getFrameRegister(const MachineFunction &MF) const {
  return SymPl::SP;
}
