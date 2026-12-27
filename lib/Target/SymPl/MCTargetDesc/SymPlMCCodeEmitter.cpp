//===-- SymPlMCCodeEmitter.cpp - SymPl 代码发射器 --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlMCCodeEmitter.h"
#include "SymPlMCTargetDesc.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/Support/EndianStream.h"
#include "llvm/Support/Endian.h"

using namespace llvm;

void SymPlMCCodeEmitter::encodeInstruction(
    const MCInst &Inst, raw_ostream &OS,
    SmallVectorImpl<MCFixup> &Fixups, const MCSubtargetInfo &STI) const {
  // 占位符：生成 32 位指令编码
  // 在 TableGen 生成指令定义后填充
  uint32_t Binary = 0;

  // 以大端格式写入 32 位指令
  support::endian::write<uint32_t>(OS, Binary, support::big);
}

unsigned SymPlMCCodeEmitter::getMachineOpValue(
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

MCCodeEmitter *llvm::createSymPlMCCodeEmitter(const MCInstrInfo &MCII,
                                                     const MCRegisterInfo &MRI,
                                                     MCContext &Ctx) {
  return new SymPlMCCodeEmitter(Ctx);
}
