//===-- SymphonyPlusMCCodeEmitter.h - SymphonyPlus Code Emitter ---------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSMCCODEEMITTER_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSMCCODEEMITTER_H

#include "llvm/MC/MCCodeEmitter.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCSubtargetInfo.h"

namespace llvm {

class SymphonyPlusMCCodeEmitter : public MCCodeEmitter {
  MCContext &Ctx;

public:
  SymphonyPlusMCCodeEmitter(MCContext &Ctx) : Ctx(Ctx) {}

  ~SymphonyPlusMCCodeEmitter() override = default;

  void encodeInstruction(const MCInst &Inst, SmallVectorImpl<char> &CB,
                        SmallVectorImpl<MCFixup> &Fixups,
                        const MCSubtargetInfo &STI) const override;

  unsigned getMachineOpValue(const MCInst &MI, const MCOperand &MO,
                             SmallVectorImpl<MCFixup> &Fixups,
                             const MCSubtargetInfo &STI) const;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSMCCODEEMITTER_H
