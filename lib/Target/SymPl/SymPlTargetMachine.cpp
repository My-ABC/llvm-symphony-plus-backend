//===-- SymPlTargetMachine.cpp - SymPl 目标机器 ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlTargetMachine.h"
#include "SymPlAsmPrinter.h"
#include "SymPlISelDAGToDAG.h"
#include "SymPlTargetInfo.h"
#include "llvm/CodeGen/TargetPassConfig.h"
#include "llvm/CodeGen/TargetLoweringObjectFileImpl.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/Function.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Target/TargetOptions.h"

using namespace llvm;

// MC 层初始化的前向声明
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymPlTargetMC();

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymPlTarget() {
  LLVMInitializeSymPlTargetInfo();
  LLVMInitializeSymPlTargetMC();
  RegisterTargetMachine<SymPlTargetMachine> X(getTheSymPlTarget());
  RegisterAsmPrinter<SymPlAsmPrinter> Y(getTheSymPlTarget());
}

static const char *getDataLayoutString(const Triple &TT) {
  // Symphony Plus 是 32 位大端架构
  // 指针 32 位；i64 由两个 32 位寄存器承载；仅支持 32 位原生整数
  return "E-m:e-p:32:32-i64:32-n32-S32";
}

SymPlTargetMachine::SymPlTargetMachine(
    const Target &T, const Triple &TT, StringRef CPU, StringRef FS,
    const TargetOptions &Options, Optional<Reloc::Model> RM,
    Optional<CodeModel::Model> CM, CodeGenOpt::Level OL, bool JIT)
    : LLVMTargetMachine(T, getDataLayoutString(TT), TT, CPU, FS, Options,
                        RM.getValueOr(Reloc::Static),
                        CM.getValueOr(CodeModel::Small), OL),
      Subtarget(TT, CPU, CPU, FS, *this) {

  TLOF = std::make_unique<TargetLoweringObjectFileELF>();
  initAsmInfo();
}

namespace {
class SymPlPassConfig : public TargetPassConfig {
public:
  SymPlPassConfig(SymPlTargetMachine &TM, PassManagerBase &PM)
      : TargetPassConfig(TM, PM) {}

  SymPlTargetMachine &getSymPlTargetMachine() const {
    return getTM<SymPlTargetMachine>();
  }

  bool addInstSelector() override {
    // 安装 SymPl DAG 指令选择器
    addPass(createSymPlISelDag(getSymPlTargetMachine(), getOptLevel()));
    return false;
  }

  void addIRPasses() override {
    TargetPassConfig::addIRPasses();
  }

  void addPreEmitPass() override {
    TargetPassConfig::addPreEmitPass();
  }
};
} // namespace

TargetPassConfig *SymPlTargetMachine::createPassConfig(
    PassManagerBase &PM) {
  return new SymPlPassConfig(*this, PM);
}

// OOT 插件场景下 llc/clang -load 只 dlopen 库，不会调用
// LLVMInitializeAllTargets；通过静态初始化器在加载时完成注册。
namespace {
struct SymPlStaticInitializer {
  SymPlStaticInitializer() { LLVMInitializeSymPlTarget(); }
} SymPlStaticInit;
} // namespace
