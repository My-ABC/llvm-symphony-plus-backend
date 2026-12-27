//===-- SymphonyPlusELFObjectWriter.cpp - SymphonyPlus ELF Writer ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusELFObjectWriter.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCELFObjectWriter.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCValue.h"

using namespace llvm;

SymphonyPlusELFObjectWriter::SymphonyPlusELFObjectWriter(uint8_t OSABI)
    : MCELFObjectTargetWriter(/*Is64Bit*/ false, OSABI, 0, // Custom architecture (to be defined)
                              /*HasRelocationAddend*/ true) {}

unsigned SymphonyPlusELFObjectWriter::getRelocType(
    MCContext &Ctx, const MCValue &Target, const MCFixup &Fixup,
    bool IsPCRel) const {
  // TODO: Define relocation types
  return ELF::R_NONE;
}

MCObjectTargetWriter *llvm::createSymphonyPlusELFObjectWriter(uint8_t OSABI) {
  return new SymphonyPlusELFObjectWriter(OSABI);
}
