//===-- SymphonyPlus.h - Top-level interface for SymphonyPlus target ----===//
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

// Target registration function (called from initialization)
Target &getTheSymphonyPlusTarget();

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_SYMPHONYPLUS_H
