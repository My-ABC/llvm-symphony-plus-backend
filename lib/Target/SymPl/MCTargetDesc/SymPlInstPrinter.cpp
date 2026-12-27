//===-- SymPlInstPrinter.cpp - SymPl 指令打印器 ---------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlInstPrinter.h"
#include "llvm/MC/MCAsmInfo.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/Support/FormattedStream.h"

using namespace llvm;

SymPlInstPrinter::SymPlInstPrinter(const MCAsmInfo &MAI,
                                                 const MCInstrInfo &MII,
                                                 const MCRegisterInfo &MRI)
    : MCInstPrinter(MAI, MII, MRI) {}

std::pair<const char *, uint64_t>
SymPlInstPrinter::getMnemonic(const MCInst *MI) {
  // 暂无指令别名
  return {nullptr, 0};
}

void SymPlInstPrinter::printInst(const MCInst *MI, uint64_t Address,
                                       StringRef Annot,
                                       const MCSubtargetInfo &STI,
                                       raw_ostream &O) {
  // TODO: 在 TableGen 设置完成后实现指令打印
  O << "<instruction>";
  printAnnotation(O, Annot);
}
