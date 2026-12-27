//===-- SymPlMCTargetDesc.h - SymPl 目标描述 ----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_H
#define LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_H

#include "llvm/ADT/Triple.h"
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

MCAsmBackend *createSymPlAsmBackend(const Target &T,
                                           const MCSubtargetInfo &STI,
                                           const MCRegisterInfo &MRI,
                                           const MCTargetOptions &Options);

MCCodeEmitter *createSymPlMCCodeEmitter(const MCInstrInfo &MCII,
                                               const MCRegisterInfo &MRI,
                                               MCContext &Ctx);

// TODO: ELF object writer - 暂缓，目前使用汇编输出
// MCObjectTargetWriter *createSymPlELFObjectWriter(uint8_t OSABI);

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_H
