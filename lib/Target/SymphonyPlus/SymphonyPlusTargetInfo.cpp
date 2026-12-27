//===-- SymphonyPlusTargetInfo.cpp - SymphonyPlus 目标实现 ---===//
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
  // 注册目标为通用目标（不绑定到特定的 Triple）
  RegisterTarget X(getTheSymphonyPlusTarget(), "symphonyplus",
                       "Symphony Plus v1.1", "SymphonyPlus");
}

// MC 层初始化的前向声明
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTargetMC();

// 插件初始化 - 在库加载时调用
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTarget() {
  LLVMInitializeSymphonyPlusTargetInfo();
  LLVMInitializeSymphonyPlusTargetMC();
}
