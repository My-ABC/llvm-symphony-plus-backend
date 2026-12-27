//===-- SymphonyPlusTargetMachine.cpp - SymphonyPlus Target Machine ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusTargetMachine.h"
#include "SymphonyPlusTargetInfo.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/TargetRegistry.h"
#include "llvm/Target/TargetOptions.h"

using namespace llvm;

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTarget() {
  RegisterTargetMachine<SymphonyPlusTargetMachine> X(getTheSymphonyPlusTarget());
}

static const char *getDataLayoutString(const Triple &TT) {
  // Symphony Plus is a 32-bit little-endian architecture
  // 16 general-purpose registers (r1-r12, sp, flags, zr)
  // 32-bit pointers and integers
  return "e-m:e-p:32:32-i64:64-f80:128-n8:16:32:64-S128";
}

SymphonyPlusTargetMachine::SymphonyPlusTargetMachine(
    const Target &T, const Triple &TT, StringRef CPU, StringRef FS,
    const TargetOptions &Options, Reloc::Model RM, CodeModel::Model CM,
    CodeGenOpt::Level OL)
    : LLVMTargetMachine(T, getDataLayoutString(TT), TT, CPU, FS, Options,
                        RM, CM, OL) {

  initAsmInfo();
}

namespace {
class SymphonyPlusPassConfig : public TargetPassConfig {
public:
  SymphonyPlusPassConfig(SymphonyPlusTargetMachine &TM, PassManagerBase &PM)
      : TargetPassConfig(TM, PM) {}

  SymphonyPlusTargetMachine &getSymphonyPlusTargetMachine() const {
    return getTM<SymphonyPlusTargetMachine>();
  }

  bool addInstSelector() override {
    // TODO: Implement instruction selector
    return false;
  }

  void addIRPasses() override {
    TargetPassConfig::addIRPasses();
  }

  void addPreEmitPass() override {
    TargetPassConfig::addPreEmitPass();
  }
};
} // namespace

TargetPassConfig *SymphonyPlusTargetMachine::createPassConfig(
    PassManagerBase &PM) {
  return new SymphonyPlusPassConfig(*this, PM);
}
