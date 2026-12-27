//===-- SymPlAsmPrinter.h - SymPl 汇编打印器 --------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_SYMPLASMPRINTER_H
#define LLVM_LIB_TARGET_SYMPL_SYMPLASMPRINTER_H

#include "llvm/CodeGen/AsmPrinter.h"

namespace llvm {

class SymPlAsmPrinter : public AsmPrinter {
public:
  SymPlAsmPrinter(TargetMachine &TM, std::unique_ptr<MCStreamer> &&Streamer);

  void emitInstruction(const MachineInstr *MI) override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPL_SYMPLASMPRINTER_H
