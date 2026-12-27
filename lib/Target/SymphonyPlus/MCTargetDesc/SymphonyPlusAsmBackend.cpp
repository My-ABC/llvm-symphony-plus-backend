//===-- SymphonyPlusAsmBackend.cpp - SymphonyPlus Assembler Backend ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusAsmBackend.h"
#include "SymphonyPlusMCTargetDesc.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCFixupKindInfo.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/Support/EndianStream.h"

using namespace llvm;

SymphonyPlusAsmBackend::SymphonyPlusAsmBackend(const MCSubtargetInfo &STI)
    : MCAsmBackend(llvm::endianness::little) {}

void SymphonyPlusAsmBackend::applyFixup(const MCAssembler &Asm,
                                        const MCFixup &Fixup,
                                        const MCValue &Target,
                                        MutableArrayRef<char> Data,
                                        uint64_t Value, bool IsResolved,
                                        const MCSubtargetInfo *STI) const {
  uint64_t Offset = Fixup.getOffset();
  unsigned NumBytes = 4; // Symphony Plus is 32-bit

  if (Offset + NumBytes > Data.size()) {
    Asm.getContext().reportError(Fixup.getLoc(),
                                 "fixup offset exceeds data size");
    return;
  }

  // Apply the fixup in little-endian format
  for (unsigned i = 0; i < NumBytes; ++i) {
    Data[Offset + i] = (Value >> (i * 8)) & 0xFF;
  }
}

bool SymphonyPlusAsmBackend::writeNopData(raw_ostream &OS,
                                           uint64_t Count) const {
  // NOP instruction is 0x00000000
  for (uint64_t i = 0; i < Count; i += 4) {
    support::endian::write<uint32_t>(OS, 0x00000000,
                                     llvm::endianness::little);
  }
  return true;
}

std::unique_ptr<MCObjectTargetWriter>
SymphonyPlusAsmBackend::createObjectTargetWriter() const {
  // TODO: ELF object writer - deferred, using assembly output for now
  return nullptr;
}

MCAsmBackend *llvm::createSymphonyPlusAsmBackend(const Target &T,
                                                 const MCSubtargetInfo &STI,
                                                 const MCRegisterInfo &MRI,
                                                 const MCTargetOptions &Options) {
  return new SymphonyPlusAsmBackend(STI);
}
