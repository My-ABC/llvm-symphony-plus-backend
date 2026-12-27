//===-- SymphonyPlusTargetMachine.h - SymphonyPlus Target Machine --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSTARGETMACHINE_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSTARGETMACHINE_H

#include "llvm/Target/TargetMachine.h"
#include "llvm/IR/DataLayout.h"

namespace llvm {

class SymphonyPlusTargetMachine : public LLVMTargetMachine {
public:
  SymphonyPlusTargetMachine(const Target &T, const Triple &TT, StringRef CPU,
                            StringRef FS, const TargetOptions &Options,
                            Reloc::Model RM, CodeModel::Model CM,
                            CodeGenOpt::Level OL);

  TargetPassConfig *createPassConfig(PassManagerBase &PM) override;

  TargetLoweringObjectFile *getObjFileLowering() const override {
    return TLOF.get();
  }

private:
  std::unique_ptr<TargetLoweringObjectFile> TLOF;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSTARGETMACHINE_H
