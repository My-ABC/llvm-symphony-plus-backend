//===-- SymPlInstPrinter.h - SymPl 指令打印器 -------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_SYMPLINSTPRINTER_H
#define LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_SYMPLINSTPRINTER_H

#include "llvm/MC/MCInstPrinter.h"

namespace llvm {
class MCAsmInfo;
class MCInstrInfo;
class MCRegisterInfo;

class SymPlInstPrinter : public MCInstPrinter {
public:
  SymPlInstPrinter(const MCAsmInfo &MAI, const MCInstrInfo &MII,
                         const MCRegisterInfo &MRI);

  std::pair<const char *, uint64_t> getMnemonic(const MCInst *MI) override;

  void printInst(const MCInst *MI, uint64_t Address, StringRef Annot,
                 const MCSubtargetInfo &STI, raw_ostream &O) override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPL_MCTARGETDESC_SYMPLINSTPRINTER_H
