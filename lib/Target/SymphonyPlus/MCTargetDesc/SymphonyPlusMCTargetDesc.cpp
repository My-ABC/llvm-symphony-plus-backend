//===-- SymphonyPlusMCTargetDesc.cpp - SymphonyPlus Target Descriptions ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusMCTargetDesc.h"
#include "SymphonyPlusInstPrinter.h"
#include "SymphonyPlusMCAsmInfo.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

#define GET_INSTRINFO_MC_DESC
#include "SymphonyPlusGenInstrInfo.inc"

#define GET_SUBTARGETINFO_MC_DESC
#include "SymphonyPlusGenSubtargetInfo.inc"

#define GET_REGINFO_MC_DESC
#include "SymphonyPlusGenRegisterInfo.inc"

static MCInstrInfo *createSymphonyPlusMCInstrInfo() {
  MCInstrInfo *X = new MCInstrInfo();
  InitSymphonyPlusMCInstrInfo(X);
  return X;
}

static MCRegisterInfo *createSymphonyPlusMCRegisterInfo(const Triple &TT) {
  MCRegisterInfo *X = new MCRegisterInfo();
  InitSymphonyPlusMCRegisterInfo(X, 0); // PC register
  return X;
}

static MCSubtargetInfo *createSymphonyPlusMCSubtargetInfo(const Triple &TT,
                                                         StringRef CPU,
                                                         StringRef FS) {
  return createMCSubtargetInfoImpl(TT, CPU, /*TuneCPU*/ CPU, FS);
}

static MCAsmInfo *createSymphonyPlusMCAsmInfo(const MCRegisterInfo &MRI,
                                              const Triple &TT,
                                              const MCTargetOptions &Options) {
  MCAsmInfo *MAI = new SymphonyPlusMCAsmInfo(TT);

  MAI->setPrivateGlobalPrefix(".L");
  MAI->setExceptionsType(ExceptionHandling::DwarfCFI);
  MAI->setCommentString(";");
  MAI->setAlignmentIsInBytes(false);

  return MAI;
}

static MCInstPrinter *createSymphonyPlusMCInstPrinter(const Triple &T,
                                                      unsigned SyntaxVariant,
                                                      const MCAsmInfo &MAI,
                                                      const MCInstrInfo &MII,
                                                      const MCRegisterInfo &MRI) {
  return new SymphonyPlusInstPrinter(MAI, MII, MRI);
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSymphonyPlusTargetMC() {
  Target &T = getTheSymphonyPlusTarget();
  RegisterMCAsmInfo<SymphonyPlusMCAsmInfo> X(T);
  RegisterMCInstrInfo Y(T);
  RegisterMCRegInfo Z(T);
  RegisterMCSubtargetInfo W(T);

  TargetRegistry::RegisterMCInstPrinter(T, createSymphonyPlusMCInstPrinter);
  TargetRegistry::RegisterMCCodeEmitter(T, createSymphonyPlusMCCodeEmitter);
  TargetRegistry::RegisterMCAsmBackend(T, createSymphonyPlusAsmBackend);
  // TODO: ELF object writer - deferred, using assembly output for now
  // TargetRegistry::RegisterObjectTarget(T, createSymphonyPlusELFObjectWriter);
}
