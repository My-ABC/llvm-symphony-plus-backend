//===-- SymphonyPlusMCTargetDesc.h - SymphonyPlus Target Descriptions ----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_H

#include "llvm/TargetParser/Triple.h"
#include <stdint.h>

namespace llvm {
class MCAsmBackend;
class MCCodeEmitter;
class MCContext;
class MCInstrInfo;
class MCRegisterInfo;
class MCSubtargetInfo;
class MCStreamer;
class MCTargetOptions;
class StringRef;
class Target;
class raw_pwrite_stream;

MCAsmBackend *createSymphonyPlusAsmBackend(const Target &T,
                                           const MCSubtargetInfo &STI,
                                           const MCRegisterInfo &MRI,
                                           const MCTargetOptions &Options);

MCCodeEmitter *createSymphonyPlusMCCodeEmitter(const MCInstrInfo &MCII,
                                               MCContext &Ctx);

// TODO: ELF object writer - deferred, using assembly output for now
// MCObjectTargetWriter *createSymphonyPlusELFObjectWriter(uint8_t OSABI);

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_H
