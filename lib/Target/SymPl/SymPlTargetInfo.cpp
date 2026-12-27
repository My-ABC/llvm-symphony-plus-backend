//===-- SymPlTargetInfo.cpp - SymPl 目标实现 ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlTargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/TargetSelect.h"

using namespace llvm;

Target &llvm::getTheSymPlTarget() {
  static Target TheSymPlTarget;
  return TheSymPlTarget;
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymPlTargetInfo() {
  // 注册目标为通用目标（不绑定到特定的 Triple）
  RegisterTarget X(getTheSymPlTarget(), "symphonyplus",
                       "Symphony Plus v1.2", "SymPl");
}

// MC 层初始化的前向声明
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymPlTargetMC();

// 插件初始化 - 在库加载时调用
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymPlTarget() {
  LLVMInitializeSymPlTargetInfo();
  LLVMInitializeSymPlTargetMC();
}
