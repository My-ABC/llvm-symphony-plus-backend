//===-- SymPlSubtarget.h - SymPl 子目标 --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_SYMPLSUBTARGET_H
#define LLVM_LIB_TARGET_SYMPL_SYMPLSUBTARGET_H

#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/IR/DataLayout.h"
#include "SymPlFrameLowering.h"
#include "SymPlInstrInfo.h"
#include "SymPlRegisterInfo.h"
#include "SymPlSelectionDAGInfo.h"
#include "SymPlTargetLowering.h"

namespace llvm {

class SymPlSubtarget : public TargetSubtargetInfo {
public:
  SymPlSubtarget(const Triple &TT, StringRef CPU, StringRef TuneCPU,
                 StringRef FS, const TargetMachine &TM);

  const SymPlInstrInfo *getInstrInfo() const override { return &InstrInfo; }
  const SymPlFrameLowering *getFrameLowering() const override {
    return &FrameLowering;
  }
  const SymPlTargetLowering *getTargetLowering() const override {
    return &TargetLowering;
  }
  const SymPlSelectionDAGInfo *getSelectionDAGInfo() const override {
    return &SelectionDAGInfo;
  }
  const SymPlRegisterInfo *getRegisterInfo() const override {
    return &RegisterInfo;
  }

private:
  SymPlRegisterInfo RegisterInfo;
  SymPlInstrInfo InstrInfo;
  SymPlFrameLowering FrameLowering;
  SymPlTargetLowering TargetLowering;
  SymPlSelectionDAGInfo SelectionDAGInfo;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPL_SYMPLSUBTARGET_H
