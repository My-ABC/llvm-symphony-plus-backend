//===-- SymphonyPlusTargetInfo.cpp - SymphonyPlus Target Implementation ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusTargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/TargetSelect.h"

using namespace llvm;

Target &llvm::getTheSymphonyPlusTarget() {
  static Target TheSymphonyPlusTarget;
  return TheSymphonyPlusTarget;
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTargetInfo() {
  // Register the target as a generic target (not tied to a specific Triple)
  RegisterTarget X(getTheSymphonyPlusTarget(), "symphonyplus",
                       "Symphony Plus v1.1", "SymphonyPlus");
}

// Forward declaration for MC layer initialization
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTargetMC();

// Plugin initialization - called when the library is loaded
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTarget() {
  LLVMInitializeSymphonyPlusTargetInfo();
  LLVMInitializeSymphonyPlusTargetMC();
}
