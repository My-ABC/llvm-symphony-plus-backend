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
    // 硬件没有 sext 指令：sign_extend_inreg 手动展开为
    //   (asr (lsl x, 32-n), 32-n)，n = 源位宽
    if (N->getOpcode() == ISD::SIGN_EXTEND_INREG) {
      // 操作数 1 是 VALUETYPE 节点（VTSDNode），记录源类型
      unsigned SrcBits = cast<VTSDNode>(N->getOperand(1).getNode())
                             ->getVT()
                             .getSizeInBits()
                             .getFixedValue();
      unsigned ShAmt = 32 - SrcBits;
      SDLoc DL(N);
      SDValue Imm = CurDAG->getTargetConstant(ShAmt, DL, MVT::i32);
      SDNode *Sh = CurDAG->getMachineNode(
          SymPl::LSLri, DL, MVT::i32, {N->getOperand(0), Imm});
      SDNode *Res = CurDAG->getMachineNode(
          SymPl::ASRri, DL, MVT::i32, {SDValue(Sh, 0), Imm});
      ReplaceNode(N, Res);
      return;
    }
    SelectCode(N);
  }
};

} // end anonymous namespace

/// createSymPlISelDag - 指令选择 pass。
FunctionPass *llvm::createSymPlISelDag(SymPlTargetMachine &TM,
                                       CodeGenOpt::Level OptLevel) {
  return new SymPlDAGToDAGISel(TM, OptLevel);
}
