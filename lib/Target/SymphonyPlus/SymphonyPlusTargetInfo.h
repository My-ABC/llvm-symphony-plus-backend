//===-- SymphonyPlusTargetInfo.h - SymphonyPlus 目标信息 ----*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSTARGETINFO_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSTARGETINFO_H

namespace llvm {
class Target;
class Triple;

// 获取 SymphonyPlus 目标
Target &getTheSymphonyPlusTarget();

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUSTARGETINFO_H
