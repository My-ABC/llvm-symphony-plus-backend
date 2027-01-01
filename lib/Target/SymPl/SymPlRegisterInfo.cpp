//===-- SymPlRegisterInfo.cpp - SymPl 寄存器信息 -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlRegisterInfo.h"
#include "SymPl.h"
#include "SymPlFrameLowering.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"

#define GET_REGINFO_ENUM
#include "SymPlGenRegisterInfo.inc"

#define GET_INSTRINFO_ENUM
#include "SymPlGenInstrInfo.inc"

#define GET_REGINFO_TARGET_DESC
#include "SymPlGenRegisterInfo.inc"

using namespace llvm;

SymPlRegisterInfo::SymPlRegisterInfo()
    : SymPlGenRegisterInfo(0) {}

// ABI（docs/function-abi.txt）：r3-r13 为被调用者保存；r1/r2 为调用者保存
static const MCPhysReg CalleeSavedRegs[] = {
    SymPl::R3,  SymPl::R4,  SymPl::R5,  SymPl::R6,  SymPl::R7,
    SymPl::R8,  SymPl::R9,  SymPl::R10, SymPl::R11, SymPl::R12,
    SymPl::R13, 0};

const uint32_t *
SymPlRegisterInfo::getCallPreservedMask(const MachineFunction &MF,
                                               CallingConv::ID CC) const {
  // 16 个寄存器 -> 1 个 uint32；bit3..bit13 对应 r3..r13
  static const uint32_t CalleeSavedRegMask[] = {0x00003FF8};
  return CalleeSavedRegMask;
}

const MCPhysReg *
SymPlRegisterInfo::getCalleeSavedRegs(const MachineFunction *MF) const {
  return CalleeSavedRegs;
}

BitVector SymPlRegisterInfo::getReservedRegs(
    const MachineFunction &MF) const {
  BitVector Reserved(getNumRegs());

  // ZR (0) - 硬零寄存器，始终保留
  Reserved.set(SymPl::ZR);

  // SP (14) - 栈指针，保留给 FrameLowering
  Reserved.set(SymPl::SP);

  // FLAGS (15) - 标志寄存器，由 cmp 和 ALU 指令写入，由条件跳转读取
  Reserved.set(SymPl::FLAGS);

  return Reserved;
}

void SymPlRegisterInfo::eliminateFrameIndex(
    MachineBasicBlock::iterator MI, int SPAdj, unsigned FIOperandNum,
    RegScavenger *RS) const {
  MachineFunction &MF = *MI->getMF();
  MachineFrameInfo &MFI = MF.getFrameInfo();
  const TargetInstrInfo &TII = *MF.getSubtarget().getInstrInfo();
  int FI = MI->getOperand(FIOperandNum).getIndex();
  int64_t Offset = MFI.getObjectOffset(FI) + MFI.getOffsetAdjustment();

  Register Addr = MF.getRegInfo().createVirtualRegister(&SymPl::GPRRegClass);
  MachineBasicBlock &MBB = *MI->getParent();
  const DebugLoc &DL = MI->getDebugLoc();

  if (Offset >= 0) {
    BuildMI(MBB, MI, DL, TII.get(SymPl::ADDri), Addr)
        .addReg(SymPl::SP)
        .addImm(static_cast<int64_t>(Offset));
  } else {
    BuildMI(MBB, MI, DL, TII.get(SymPl::SUBri), Addr)
        .addReg(SymPl::SP)
        .addImm(static_cast<int64_t>(-Offset));
  }
  MI->getOperand(FIOperandNum).ChangeToRegister(Addr, false);
}

Register
SymPlRegisterInfo::getFrameRegister(const MachineFunction &MF) const {
  return SymPl::SP;
}
