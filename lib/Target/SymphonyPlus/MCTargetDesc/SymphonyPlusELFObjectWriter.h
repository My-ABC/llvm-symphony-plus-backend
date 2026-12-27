//===-- SymphonyPlusELFObjectWriter.h - SymphonyPlus ELF Writer ---------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSELFOBJECTWRITER_H
#define LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSELFOBJECTWRITER_H

#include "llvm/MC/MCELFObjectWriter.h"

namespace llvm {

class SymphonyPlusELFObjectWriter : public MCELFObjectTargetWriter {
public:
  SymphonyPlusELFObjectWriter(uint8_t OSABI);

  ~SymphonyPlusELFObjectWriter() override = default;

protected:
  unsigned getRelocType(MCContext &Ctx, const MCValue &Target,
                       const MCFixup &Fixup, bool IsPCRel) const override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SYMPHONYPLUS_MCTARGETDESC_SYMPHONYPLUSELFOBJECTWRITER_H
