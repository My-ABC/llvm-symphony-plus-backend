//===-- SymPlInstrInfo.cpp - SymPl 指令信息 -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"

#define GET_REGINFO_ENUM
#include "SymPlGenRegisterInfo.inc"

#define GET_INSTRINFO_ENUM
#include "SymPlGenInstrInfo.inc"

#include "SymPlInstrInfo.h"

#define GET_INSTRINFO_CTOR_DTOR
#include "SymPlGenInstrInfo.inc"

#include "SymPlSubtarget.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"

using namespace llvm;

SymPlInstrInfo::SymPlInstrInfo(const SymPlSubtarget &STI)
    : SymPlGenInstrInfo(TargetOpcode::PHI, TargetOpcode::PHI, -1,
                        SymPl::RETI) {}

void SymPlInstrInfo::copyPhysReg(MachineBasicBlock &MBB,
                                 MachineBasicBlock::iterator I,
                                 const DebugLoc &DL, MCRegister DestReg,
                                 MCRegister SrcReg, bool KillSrc) const {
  if (DestReg == SrcReg)
    return;

  // TODO: SP/ZR/FLAGS 不在 GPRRegClass 中，需要时再补特殊路径
  BuildMI(MBB, I, DL, get(SymPl::MOVRR), DestReg)
      .addReg(SrcReg, getKillRegState(KillSrc));
}

unsigned SymPlInstrInfo::isLoadFromStackSlot(
    const MachineInstr &MI, int &FrameIndex) const {
  return 0;
}

unsigned SymPlInstrInfo::isStoreToStackSlot(
    const MachineInstr &MI, int &FrameIndex) const {
  // push 的操作数是栈指针偏移，不是帧索引；暂不报告
  return 0;
}

bool SymPlInstrInfo::analyzeBranch(
    MachineBasicBlock &MBB, MachineBasicBlock *&TBB, MachineBasicBlock *&FBB,
    SmallVectorImpl<MachineOperand> &Cond, bool AllowModify) const {
  MachineBasicBlock::iterator I = MBB.getFirstTerminator();
  if (I == MBB.end())
    return false;

  if (!I->isUnconditionalBranch()) {
    // 条件跳转：目标为第二个操作数中的 MBB
    if (I->getDesc().isBranch() && I->getNumOperands() >= 2 &&
        I->getOperand(1).isMBB()) {
      TBB = I->getOperand(1).getMBB();
      Cond.push_back(MachineOperand::CreateImm(I->getOpcode()));
      return true;
    }
    return false;
  }

  TBB = I->getOperand(0).getMBB();
  return true;
}

unsigned SymPlInstrInfo::removeBranch(MachineBasicBlock &MBB,
                                      int *BytesRemoved) const {
  MachineBasicBlock::iterator I = MBB.getFirstTerminator();
  if (I == MBB.end())
    return 0;

  if (!I->isUnconditionalBranch()) {
    // 条件分支：移除整个终结指令
    unsigned Size = I->getDesc().getSize();
    I->eraseFromParent();
    if (BytesRemoved)
      *BytesRemoved += Size;
    return 1;
  }

  unsigned Size = I->getDesc().getSize();
  I->eraseFromParent();
  if (BytesRemoved)
    *BytesRemoved += Size;
  return 1;
}

unsigned SymPlInstrInfo::insertBranch(
    MachineBasicBlock &MBB, MachineBasicBlock *TBB, MachineBasicBlock *FBB,
    ArrayRef<MachineOperand> Cond, const DebugLoc &DL, int *BytesAdded) const {
  if (Cond.empty() && FBB == nullptr) {
    // 无条件跳转：jmp
    BuildMI(&MBB, DL, get(SymPl::JMPI)).addMBB(TBB);
    if (BytesAdded)
      *BytesAdded += 4;
    return 1;
  }

  // TODO: 条件跳转插入
  return 0;
}
