//===-- SymPlTargetLowering.cpp - SymPl 目标 lowering ========//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// 实现 docs/function-abi.txt 描述的调用约定：
//   - 参数槽位：r1, r2, r3, r4，然后栈（每槽位 32 位）
//   - 返回值：i32/指针 -> r1；i64 -> r1(高32) + r2(低32)
//   - r1/r2 调用者保存；r3-r13 被调用者保存
//   - i64 参数/返回值由 SelectionDAG 拆成两个 i32 part（大端：高半在前）
//
//===----------------------------------------------------------------------===//

#include "SymPlTargetLowering.h"
#include "SymPl.h"
#include "SymPlRegisterInfo.h"
#include "SymPlSubtarget.h"
#include "SymPl.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineMemOperand.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetLoweringObjectFileImpl.h"
#include "llvm/IR/CallingConv.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/ErrorHandling.h"

#define GET_REGINFO_ENUM
#include "SymPlGenRegisterInfo.inc"

using namespace llvm;

// 参数/返回值使用的寄存器（按 ABI 顺序）
static const MCPhysReg ArgRegs[] = {SymPl::R1, SymPl::R2, SymPl::R3, SymPl::R4};
static const unsigned NumArgRegs = array_lengthof(ArgRegs);

SymPlTargetLowering::SymPlTargetLowering(const TargetMachine &TM,
                                         const SymPlSubtarget &STI)
    : TargetLowering(TM) {
  // 32 位 GPR
  addRegisterClass(MVT::i32, &SymPl::GPRRegClass);

  // 计算寄存器类派生属性（RegisterTypeForVT / NumRegistersForVT 等）
  computeRegisterProperties(STI.getRegisterInfo());

  // 栈指针使用 SP（寄存器 14）
  setStackPointerRegisterToSaveRestore(SymPl::SP);

  setOperationAction(ISD::FrameIndex, MVT::i32, Custom);

  // SymPl 支持 i8/i16/i32 的栈内和内存加载/存储。
  for (auto VT : {MVT::i8, MVT::i16, MVT::i32}) {
    setOperationAction(ISD::LOAD, VT, Legal);
    setOperationAction(ISD::STORE, VT, Legal);
  }

  // 对齐要求
  setMinStackArgumentAlignment(Align(4));
  setPrefLoopAlignment(Align(4));

  // 硬件没有 sext 指令：SIGN_EXTEND_INREG 按内层类型注册 Expand，
  // legalizer 会展开为 shl+sra（LegalizeDAG.cpp ExpandNode）
  for (auto VT : {MVT::i8, MVT::i16})
    setOperationAction(ISD::SIGN_EXTEND_INREG, VT, Expand);
}

bool SymPlTargetLowering::allowsMisalignedMemoryAccesses(
    EVT VT, unsigned AddrSpace, Align Alignment,
    MachineMemOperand::Flags Flags, bool *Fast) const {
  if (Fast)
    *Fast = true;
  return true;
}

SDValue SymPlTargetLowering::LowerOperation(SDValue Op,
                                             SelectionDAG &DAG) const {
  if (Op.getOpcode() == ISD::FrameIndex) {
    const FrameIndexSDNode *FI = cast<FrameIndexSDNode>(Op);
    MachineFunction &MF = DAG.getMachineFunction();
    int64_t Offset = MF.getFrameInfo().getObjectOffset(FI->getIndex());
    if (FI->getIndex() >= 0 && Offset == 0) {
      Offset = 0;
      for (int I = 0; I <= FI->getIndex(); ++I) {
        uint64_t Size =
            alignTo(MF.getFrameInfo().getObjectSize(I), Align(4));
        Offset -= static_cast<int64_t>(Size);
      }
    }
    SDLoc DL(Op);
    SDValue SP = DAG.getRegister(SymPl::SP, MVT::i32);

    if (Offset >= 0)
      return DAG.getNode(ISD::ADD, DL, MVT::i32, SP,
                         DAG.getConstant(Offset, DL, MVT::i32));
    return DAG.getNode(ISD::SUB, DL, MVT::i32, SP,
                       DAG.getConstant(-Offset, DL, MVT::i32));
  }

  return SDValue();
}

SDValue SymPlTargetLowering::LowerFormalArguments(
    SDValue Chain, CallingConv::ID CallConv, bool isVarArg,
    const SmallVectorImpl<ISD::InputArg> &Ins, const SDLoc &dl,
    SelectionDAG &DAG, SmallVectorImpl<SDValue> &InVals) const {
  MachineFunction &MF = DAG.getMachineFunction();
  MachineRegisterInfo &RegInfo = MF.getRegInfo();

  unsigned RegSlot = 0;   // 已使用的寄存器参数槽位 (0..3 -> r1..r4)
  unsigned StackSlot = 0; // 已使用的栈参数槽位

  for (const ISD::InputArg &Arg : Ins) {
    // 每个 InputArg 已是一个 32 位 part（i64 会被拆成两个条目）
    SDValue ArgValue;
    if (RegSlot < NumArgRegs) {
      Register VReg = RegInfo.createVirtualRegister(&SymPl::GPRRegClass);
      RegInfo.addLiveIn(ArgRegs[RegSlot], VReg);
      ArgValue = DAG.getCopyFromReg(Chain, dl, VReg, MVT::i32);
      ++RegSlot;
    } else {
      // 栈传参：入口 SP+0 为返回地址，栈参数从 SP+4 开始
      int64_t Offset = 4 + 4 * (int64_t)StackSlot++;
      SDValue SP = DAG.getRegister(SymPl::SP, MVT::i32);
      SDValue ArgAddr = DAG.getNode(ISD::ADD, dl, MVT::i32, SP,
                                    DAG.getConstant(Offset, dl, MVT::i32));
      ArgValue = DAG.getLoad(MVT::i32, dl, Chain, ArgAddr,
                             MachinePointerInfo(), Align(4));
    }

    if (Arg.VT != MVT::i32)
      ArgValue = DAG.getNode(ISD::TRUNCATE, dl, Arg.VT, ArgValue);
    InVals.push_back(ArgValue);
  }

  return Chain;
}

bool SymPlTargetLowering::CanLowerReturn(
    CallingConv::ID CallConv, MachineFunction &MF, bool isVarArg,
    const SmallVectorImpl<ISD::OutputArg> &Outs,
    LLVMContext &Context) const {
  // 返回值最多占 r1..r4 四个寄存器槽位；栈返回暂不支持
  return Outs.size() <= NumArgRegs;
}

SDValue SymPlTargetLowering::LowerReturn(
    SDValue Chain, CallingConv::ID CallConv, bool isVarArg,
    const SmallVectorImpl<ISD::OutputArg> &Outs,
    const SmallVectorImpl<SDValue> &OutVals, const SDLoc &dl,
    SelectionDAG &DAG) const {
  SDValue Flag;

  for (unsigned i = 0; i < Outs.size(); ++i) {
    SDValue Arg = OutVals[i];
    MVT VT = Outs[i].VT;

    // 归一化到 i32 再写入返回寄存器
    if (VT != MVT::i32) {
      if (VT.bitsLT(MVT::i32))
        Arg = DAG.getNode(Outs[i].Flags.isSExt() ? ISD::SIGN_EXTEND
                                                 : ISD::ZERO_EXTEND,
                          dl, MVT::i32, Arg);
      else
        Arg = DAG.getNode(ISD::TRUNCATE, dl, MVT::i32, Arg);
    }

    Chain = DAG.getCopyToReg(Chain, dl, ArgRegs[i], Arg, Flag);
    Flag = Chain.getValue(1);
  }

  SmallVector<SDValue, 4> RetOps(1, Chain);
  if (Flag.getNode())
    RetOps.push_back(Flag);

  return DAG.getNode(SymPlISD::RET_FLAG, dl, MVT::Other,
                     ArrayRef<SDValue>(RetOps));
}

SDValue SymPlTargetLowering::LowerCall(
    CallLoweringInfo &CLI, SmallVectorImpl<SDValue> &InVals) const {
  SelectionDAG &DAG = CLI.DAG;
  SDLoc &DL = CLI.DL;
  auto &Outs = CLI.Outs;
  auto &OutVals = CLI.OutVals;
  auto &Ins = CLI.Ins;
  SDValue Chain = CLI.Chain;
  SDValue Callee = CLI.Callee;
  bool &IsTailCall = CLI.IsTailCall;
  CallingConv::ID CallConv = CLI.CallConv;

  // 暂不支持尾调用
  IsTailCall = false;
  if (CallConv != CallingConv::C && CallConv != CallingConv::Fast)
    report_fatal_error("SymPl: unsupported calling convention");

  // 分配参数位置：每个 OutputArg 是一个 32 位 part，顺序占用 r1..r4
  SmallVector<std::pair<unsigned, SDValue>, 4> RegsToPass;
  for (unsigned i = 0; i < Outs.size(); ++i) {
    SDValue Arg = OutVals[i];
    MVT VT = Outs[i].VT;

    if (VT != MVT::i32) {
      if (VT.bitsLT(MVT::i32))
        Arg = DAG.getNode(Outs[i].Flags.isSExt() ? ISD::SIGN_EXTEND
                                                 : ISD::ZERO_EXTEND,
                          DL, MVT::i32, Arg);
      else
        Arg = DAG.getNode(ISD::TRUNCATE, DL, MVT::i32, Arg);
    }
    if (i >= NumArgRegs)
      report_fatal_error("SymPl: stack call arguments not yet supported");
    RegsToPass.push_back({ArgRegs[i], Arg});
  }

  // 将 callee 转换为 target 节点
  if (GlobalAddressSDNode *G = dyn_cast<GlobalAddressSDNode>(Callee))
    Callee = DAG.getTargetGlobalAddress(G->getGlobal(), DL, MVT::i32);
  else if (ExternalSymbolSDNode *E = dyn_cast<ExternalSymbolSDNode>(Callee))
    Callee = DAG.getTargetExternalSymbol(E->getSymbol(), MVT::i32);

  // 拷贝参数到物理寄存器（glue 串联）
  SDValue InFlag;
  for (auto &RP : RegsToPass) {
    Chain = DAG.getCopyToReg(Chain, DL, RP.first, RP.second, InFlag);
    InFlag = Chain.getValue(1);
  }

  // 构造 CALL 节点：Chain, Callee, 参数寄存器(活性标记), InFlag
  SDVTList NodeTys = DAG.getVTList(MVT::Other, MVT::Glue);
  SmallVector<SDValue, 8> Ops;
  Ops.push_back(Chain);
  Ops.push_back(Callee);
  for (auto &RP : RegsToPass)
    Ops.push_back(DAG.getRegister(RP.first, RP.second.getValueType()));
  if (InFlag.getNode())
    Ops.push_back(InFlag);

  Chain = DAG.getNode(SymPlISD::CALL, DL, NodeTys, Ops);
  SDValue CallGlue = Chain.getValue(1);

  // 拷贝返回值：顺序占用 r1, r2, ...
  for (unsigned i = 0; i < Ins.size(); ++i) {
    SDValue Val = DAG.getCopyFromReg(Chain, DL, ArgRegs[i], MVT::i32,
                                     CallGlue).getValue(0);
    if (Ins[i].VT != MVT::i32)
      Val = DAG.getNode(ISD::TRUNCATE, DL, Ins[i].VT, Val);
    InVals.push_back(Val);
  }

  return Chain;
}
