//===-- SymPlAsmBackend.cpp - SymPl 汇编器后端 ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlAsmBackend.h"
#include "SymPlMCTargetDesc.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCFixupKindInfo.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/Support/EndianStream.h"
#include "llvm/Support/Endian.h"

#include "llvm/BinaryFormat/ELF.h"
#include "llvm/MC/MCELFObjectWriter.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/MC/MCValue.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

namespace {

// 最小 ELF object writer。ISA 目前未定义 ELF e_machine，先用 EM_NONE。
class SymPlELFObjectWriter : public MCELFObjectTargetWriter {
public:
  SymPlELFObjectWriter()
      : MCELFObjectTargetWriter(/*Is64Bit=*/false, ELF::ELFOSABI_NONE,
                                ELF::EM_NONE, /*HasRelocationAddend=*/false) {}

  unsigned getRelocType(MCContext &Ctx, const MCValue &Target,
                        const MCFixup &Fixup, bool IsPCRel) const override {
    report_fatal_error("SymPl: no relocation types defined yet");
  }
};

} // namespace

SymPlAsmBackend::SymPlAsmBackend(const MCSubtargetInfo &STI)
    : MCAsmBackend(support::big) {}

void SymPlAsmBackend::applyFixup(const MCAssembler &Asm,
                                        const MCFixup &Fixup,
                                        const MCValue &Target,
                                        MutableArrayRef<char> Data,
                                        uint64_t Value, bool IsResolved,
                                        const MCSubtargetInfo *STI) const {
  uint64_t Offset = Fixup.getOffset();
  unsigned NumBytes = 4; // Symphony Plus 是 32 位

  if (Offset + NumBytes > Data.size()) {
    Asm.getContext().reportError(Fixup.getLoc(),
                                 "fixup offset exceeds data size");
    return;
  }

  // 以大端格式应用修复
  for (unsigned i = 0; i < NumBytes; ++i) {
    Data[Offset + i] = (Value >> ((NumBytes - 1 - i) * 8)) & 0xFF;
  }
}

bool SymPlAsmBackend::writeNopData(raw_ostream &OS, uint64_t Count,
                                           const MCSubtargetInfo *STI) const {
  // NOP 指令是 0x00000000
  for (uint64_t i = 0; i < Count; i += 4) {
    support::endian::write<uint32_t>(OS, 0x00000000,
                                     support::big);
  }
  return true;
}

std::unique_ptr<MCObjectTargetWriter>
SymPlAsmBackend::createObjectTargetWriter() const {
  return std::make_unique<SymPlELFObjectWriter>();
}

MCAsmBackend *llvm::createSymPlAsmBackend(const Target &T,
                                                 const MCSubtargetInfo &STI,
                                                 const MCRegisterInfo &MRI,
                                                 const MCTargetOptions &Options) {
  return new SymPlAsmBackend(STI);
}
