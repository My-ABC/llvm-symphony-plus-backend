//===-- SymPlISelDAGToDAG.cpp - SymPl DAG 指令选择 ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPl.h"
#include "SymPlISelDAGToDAG.h"
#include "SymPlTargetMachine.h"
#include "SymPlTargetLowering.h"
#include "SymPlSubtarget.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/SelectionDAG.h"
#include "llvm/CodeGen/SelectionDAGISel.h"
#include "llvm/CodeGen/TargetLowering.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

#define DEBUG_TYPE "sympl-isel"

#define GET_INSTRINFO_ENUM
#include "SymPlGenInstrInfo.inc"

namespace {

/// SymPlDAGToDAGISel - 将 SelectionDAG 节点选择为 SymPl 机器指令。
class SymPlDAGToDAGISel : public SelectionDAGISel {
public:
  SymPlDAGToDAGISel(SymPlTargetMachine &TM, CodeGenOpt::Level OptLevel)
      : SelectionDAGISel(TM, OptLevel) {}

private:
  StringRef getPassName() const override {
    return "SymPl DAG->DAG Pattern Instruction Selection";
  }

  // TableGen 生成的匹配代码（内联定义 SelectCode）
  #include "SymPlGenDAGISel.inc"

  /// Select - 主入口：优先走 TableGen 生成的模式匹配。
  void Select(SDNode *N) override {
    SelectCode(N);
  }
};

} // end anonymous namespace

/// createSymPlISelDag - 指令选择 pass。
FunctionPass *llvm::createSymPlISelDag(SymPlTargetMachine &TM,
                                       CodeGenOpt::Level OptLevel) {
  return new SymPlDAGToDAGISel(TM, OptLevel);
}
