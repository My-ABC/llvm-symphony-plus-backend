//===-- SymPlFrameLowering.cpp - SymPl 帧下降 -----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlFrameLowering.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"

using namespace llvm;

SymPlFrameLowering::SymPlFrameLowering()
    : TargetFrameLowering(StackGrowsDown, Align(4), 0) {}

void SymPlFrameLowering::emitPrologue(MachineFunction &MF,
                                      MachineBasicBlock &MBB) const {
  // TODO: 实现函数序言（分配栈帧）
}

void SymPlFrameLowering::emitEpilogue(MachineFunction &MF,
                                      MachineBasicBlock &MBB) const {
  // TODO: 实现函数收尾（释放栈帧）
}

bool SymPlFrameLowering::hasFP(const MachineFunction &MF) const {
  // 暂不使用帧指针
  return false;
}

bool SymPlFrameLowering::hasReservedCallFrame(const MachineFunction &MF) const {
  // 暂不保留调用帧
  return false;
}
