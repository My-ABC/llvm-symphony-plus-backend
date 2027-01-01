//===-- SymPlFrameLowering.cpp - SymPl 帧下降 -----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlFrameLowering.h"
#include "SymPl.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/Support/MathExtras.h"

#define GET_INSTRINFO_ENUM
#include "SymPlGenInstrInfo.inc"

#define GET_REGINFO_ENUM
#include "SymPlGenRegisterInfo.inc"

using namespace llvm;

SymPlFrameLowering::SymPlFrameLowering()
    : TargetFrameLowering(StackGrowsDown, Align(4), 0) {}

void SymPlFrameLowering::emitPrologue(MachineFunction &MF,
                                      MachineBasicBlock &MBB) const {
  const TargetInstrInfo &TII = *MF.getSubtarget().getInstrInfo();
  MachineFrameInfo &MFI = MF.getFrameInfo();

  uint64_t StackSize = 0;
  for (int FI = 0; FI < MFI.getObjectIndexEnd(); ++FI) {
    if (FI < MFI.getObjectIndexBegin())
      continue;
    StackSize = alignTo(StackSize + MFI.getObjectSize(FI), Align(4));
  }
  if (StackSize > MFI.getStackSize())
    MFI.setStackSize(StackSize);

  for (const CalleeSavedInfo &Info : MFI.getCalleeSavedInfo()) {
    if (Info.isRestored())
      BuildMI(MBB, MBB.begin(), DebugLoc(), TII.get(SymPl::PUSHR))
          .addReg(Info.getReg());
  }

  if (StackSize == 0)
    return;

  for (uint64_t Chunk = StackSize; Chunk > 0;) {
    uint64_t Amount = Chunk > 65535 ? 65535 : Chunk;
    BuildMI(MBB, MBB.begin(), DebugLoc(), TII.get(SymPl::SUBri),
            SymPl::SP)
        .addReg(SymPl::SP)
        .addImm(static_cast<int64_t>(Amount));
    Chunk -= Amount;
  }
}

void SymPlFrameLowering::emitEpilogue(MachineFunction &MF,
                                      MachineBasicBlock &MBB) const {
  const TargetInstrInfo &TII = *MF.getSubtarget().getInstrInfo();
  MachineFrameInfo &MFI = MF.getFrameInfo();

  uint64_t StackSize = MFI.getStackSize();
  for (uint64_t Chunk = StackSize; Chunk > 0;) {
    uint64_t Amount = Chunk > 65535 ? 65535 : Chunk;
    BuildMI(MBB, MBB.end(), DebugLoc(), TII.get(SymPl::ADDri),
            SymPl::SP)
        .addReg(SymPl::SP)
        .addImm(static_cast<int64_t>(Amount));
    Chunk -= Amount;
  }

  const std::vector<CalleeSavedInfo> &CSI = MFI.getCalleeSavedInfo();
  for (auto I = CSI.rbegin(), E = CSI.rend(); I != E; ++I) {
    if (!I->isRestored())
      continue;
    BuildMI(MBB, MBB.end(), DebugLoc(), TII.get(SymPl::POP),
            I->getReg());
  }
}

bool SymPlFrameLowering::hasFP(const MachineFunction &MF) const {
  // 暂不使用帧指针
  return false;
}

bool SymPlFrameLowering::hasReservedCallFrame(const MachineFunction &MF) const {
  // 暂不保留调用帧
  return false;
}
