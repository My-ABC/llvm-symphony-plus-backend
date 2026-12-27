//===-- SymphonyPlusMCCodeEmitter.cpp - SymphonyPlus Code Emitter --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusMCCodeEmitter.h"
#include "SymphonyPlusMCTargetDesc.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/Support/EndianStream.h"

using namespace llvm;

void SymphonyPlusMCCodeEmitter::encodeInstruction(
    const MCInst &Inst, SmallVectorImpl<char> &CB,
    SmallVectorImpl<MCFixup> &Fixups, const MCSubtargetInfo &STI) const {
  // Placeholder: generate 32-bit instruction encoding
  // This will be filled in after TableGen generates the instruction definitions
  uint32_t Binary = 0;

  // Write the 32-bit instruction in little-endian format
  support::endian::write<uint32_t>(CB, Binary, llvm::endianness::little);
}

unsigned SymphonyPlusMCCodeEmitter::getMachineOpValue(
    const MCInst &MI, const MCOperand &MO, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  if (MO.isReg()) {
    return Ctx.getRegisterInfo()->getEncodingValue(MO.getReg());
  }
  if (MO.isImm()) {
    return static_cast<unsigned>(MO.getImm());
  }
  if (MO.isExpr()) {
    const MCExpr *Expr = MO.getExpr();
    Fixups.push_back(MCFixup::create(0, Expr, MCFixupKind(0)));
    return 0;
  }
  llvm_unreachable("Unhandled operand type");
}

MCCodeEmitter *llvm::createSymphonyPlusMCCodeEmitter(const MCInstrInfo &MCII,
                                                     MCContext &Ctx) {
  return new SymphonyPlusMCCodeEmitter(Ctx);
}
