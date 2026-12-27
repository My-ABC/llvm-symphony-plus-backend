//===-- SymPlMCCodeEmitter.h - SymPl 代码发射器 ---------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_SYMPLMCCODEEMITTER_H
#define LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_SYMPLMCCODEEMITTER_H

#include "llvm/MC/MCCodeEmitter.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/Support/raw_ostream.h"

namespace llvm {

class SymPlMCCodeEmitter : public MCCodeEmitter {
  MCContext &Ctx;

public:
  SymPlMCCodeEmitter(MCContext &Ctx) : Ctx(Ctx) {}

  ~SymPlMCCodeEmitter() override = default;

  void encodeInstruction(const MCInst &Inst, raw_ostream &OS,
                        SmallVectorImpl<MCFixup> &Fixups,
                        const MCSubtargetInfo &STI) const override;

  unsigned getMachineOpValue(const MCInst &MI, const MCOperand &MO,
                             SmallVectorImpl<MCFixup> &Fixups,
                             const MCSubtargetInfo &STI) const;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_SYMPLMCCODEEMITTER_H
