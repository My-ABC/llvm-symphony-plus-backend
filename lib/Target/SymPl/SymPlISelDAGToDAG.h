//===-- SymPlISelDAGToDAG.h - SymPl 指令选择器 ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_SYMPLISELDAGTODAG_H
#define LLVM_LIB_TARGET_SYMPL_SYMPLISELDAGTODAG_H

#include "llvm/Pass.h"
#include "llvm/CodeGen/TargetLowering.h"

namespace llvm {

class SymPlTargetMachine;

FunctionPass *createSymPlISelDag(SymPlTargetMachine &TM,
                                 CodeGenOpt::Level OptLevel);

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPL_SYMPLISELDAGTODAG_H
