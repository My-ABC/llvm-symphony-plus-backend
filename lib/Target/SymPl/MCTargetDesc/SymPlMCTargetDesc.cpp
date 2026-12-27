//===-- SymPlMCTargetDesc.cpp - SymPl 目标描述 ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlMCTargetDesc.h"
#include "SymPlInstPrinter.h"
#include "SymPlMCAsmInfo.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

#define GET_INSTRINFO_MC_DESC
#include "SymPlGenInstrInfo.inc"

#define GET_SUBTARGETINFO_MC_DESC
#include "SymPlGenSubtargetInfo.inc"

#define GET_REGINFO_MC_DESC
#include "SymPlGenRegisterInfo.inc"

static MCInstrInfo *createSymPlMCInstrInfo() {
  MCInstrInfo *X = new MCInstrInfo();
  InitSymPlMCInstrInfo(X);
  return X;
}

static MCRegisterInfo *createSymPlMCRegisterInfo(const Triple &TT) {
  MCRegisterInfo *X = new MCRegisterInfo();
  InitSymPlMCRegisterInfo(X, 0); // PC 寄存器
  return X;
}

static MCSubtargetInfo *createSymPlMCSubtargetInfo(const Triple &TT,
                                                         StringRef CPU,
                                                         StringRef FS) {
  return createMCSubtargetInfoImpl(TT, CPU, /*TuneCPU*/ CPU, FS);
}

static MCAsmInfo *createSymPlMCAsmInfo(const MCRegisterInfo &MRI,
                                              const Triple &TT,
                                              const MCTargetOptions &Options) {
  MCAsmInfo *MAI = new SymPlMCAsmInfo(TT);

  MAI->setPrivateGlobalPrefix(".L");
  MAI->setExceptionsType(ExceptionHandling::DwarfCFI);
  MAI->setCommentString(";");
  MAI->setAlignmentIsInBytes(false);

  return MAI;
}

static MCInstPrinter *createSymPlMCInstPrinter(const Triple &T,
                                                      unsigned SyntaxVariant,
                                                      const MCAsmInfo &MAI,
                                                      const MCInstrInfo &MII,
                                                      const MCRegisterInfo &MRI) {
  return new SymPlInstPrinter(MAI, MII, MRI);
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymPlTargetMC() {
  Target &T = getTheSymPlTarget();
  RegisterMCAsmInfo<SymPlMCAsmInfo> X(T);
  RegisterMCInstrInfo Y(T);
  RegisterMCRegInfo Z(T);
  RegisterMCSubtargetInfo W(T);

  TargetRegistry::RegisterMCInstPrinter(T, createSymPlMCInstPrinter);
  TargetRegistry::RegisterMCCodeEmitter(T, createSymPlMCCodeEmitter);
  TargetRegistry::RegisterMCAsmBackend(T, createSymPlAsmBackend);
  // TODO: ELF object writer - 暂缓，目前使用汇编输出
  // TargetRegistry::RegisterObjectTarget(T, createSymPlELFObjectWriter);
}
