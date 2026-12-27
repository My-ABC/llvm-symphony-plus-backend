//===-- SymPlTargetInfo.h - SymPl 目标信息 ----*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_SYMPLTARGETINFO_H
#define LLVM_LIB_TARGET_SYMPL_SYMPLTARGETINFO_H

namespace llvm {
class Target;
class Triple;

// 获取 SymPl 目标
Target &getTheSymPlTarget();

} // end namespace llvm

// 目标信息层初始化（注册 Target）
extern "C" void LLVMInitializeSymPlTargetInfo();

#endif // LLVM_LIB_TARGET_SYMPL_SYMPLTARGETINFO_H
