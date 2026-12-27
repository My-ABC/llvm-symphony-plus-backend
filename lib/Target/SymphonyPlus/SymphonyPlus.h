//===-- SymphonyPlus.h - SymphonyPlus 目标顶层接口 ----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUS_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUS_H

namespace llvm {
class Target;
class SymphonyPlusTargetMachine;

// 目标注册函数（从初始化调用）
Target &getTheSymphonyPlusTarget();

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUS_H
