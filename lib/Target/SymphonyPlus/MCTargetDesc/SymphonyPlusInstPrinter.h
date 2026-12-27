//===-- SymphonyPlusInstPrinter.h - SymphonyPlus Inst Printer -------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSINSTPRINTER_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSINSTPRINTER_H

#include "llvm/MC/MCInstPrinter.h"

namespace llvm {
class MCAsmInfo;
class MCInstrInfo;
class MCRegisterInfo;

class SymphonyPlusInstPrinter : public MCInstPrinter {
public:
  SymphonyPlusInstPrinter(const MCAsmInfo &MAI, const MCInstrInfo &MII,
                         const MCRegisterInfo &MRI);

  bool printInst(const MCInst *MI, uint64_t Address, StringRef Annot,
                 const MCSubtargetInfo &STI, raw_ostream &O) override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSINSTPRINTER_H
