//===-- SymPlAsmPrinter.cpp - SymPl 汇编打印器 ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlAsmPrinter.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

SymPlAsmPrinter::SymPlAsmPrinter(TargetMachine &TM,
                                 std::unique_ptr<MCStreamer> &&Streamer)
    : AsmPrinter(TM, std::move(Streamer)) {}

void SymPlAsmPrinter::emitInstruction(const MachineInstr *MI) {
  if (MI->isPseudo() || MI->isDebugInstr())
    return;

  StringRef Name = MF->getSubtarget().getInstrInfo()->getName(MI->getOpcode());
  OutStreamer->emitRawText(Name + "\n");
}
