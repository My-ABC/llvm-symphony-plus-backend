//===-- SymphonyPlusInstPrinter.cpp - SymphonyPlus Inst Printer ---------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusInstPrinter.h"
#include "llvm/MC/MCAsmInfo.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/Support/FormattedStream.h"

using namespace llvm;

SymphonyPlusInstPrinter::SymphonyPlusInstPrinter(const MCAsmInfo &MAI,
                                                 const MCInstrInfo &MII,
                                                 const MCRegisterInfo &MRI)
    : MCInstPrinter(MAI, MII, MRI) {}

bool SymphonyPlusInstPrinter::printInst(const MCInst *MI, uint64_t Address,
                                       StringRef Annot,
                                       const MCSubtargetInfo &STI,
                                       raw_ostream &O) {
  // TODO: Implement instruction printing after TableGen is set up
  O << "<instruction>";
  printAnnotation(O, Annot);
  return true;
}
