//===-- SymphonyPlusAsmBackend.h - SymphonyPlus Assembler Backend --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSASMBACKEND_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSASMBACKEND_H

#include "llvm/MC/MCAsmBackend.h"
#include "llvm/MC/MCObjectWriter.h"

namespace llvm {
class MCAssembler;
class MCContext;
class MCFixup;
class MCSubtargetInfo;
class SymphonyPlusAsmBackend : public MCAsmBackend {
public:
  SymphonyPlusAsmBackend(const MCSubtargetInfo &STI);

  unsigned getNumFixupKinds() const override { return 0; }

  void applyFixup(const MCAssembler &Asm, const MCFixup &Fixup,
                  const MCValue &Target, MutableArrayRef<char> Data,
                  uint64_t Value, bool IsResolved,
                  const MCSubtargetInfo *STI) const override;

  bool mayNeedRelaxation(const MCInst &Inst,
                         const MCSubtargetInfo &STI) const override {
    return false;
  }

  bool fixupNeedsRelaxation(const MCFixup &Fixup, uint64_t Value,
                            const MCRelaxableFragment *DF,
                            const MCAsmLayout &Layout) const override {
    return false;
  }

  void relaxInstruction(MCInst &Inst,
                         const MCSubtargetInfo &STI) const override {}

  bool writeNopData(raw_ostream &OS, uint64_t Count) const override;

  std::unique_ptr<MCObjectTargetWriter>
  createObjectTargetWriter() const override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSASMBACKEND_H
