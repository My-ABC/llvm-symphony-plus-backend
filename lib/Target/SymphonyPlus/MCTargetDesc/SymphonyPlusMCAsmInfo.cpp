//===-- SymphonyPlusMCAsmInfo.cpp - SymphonyPlus Asm Properties ------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymphonyPlusMCAsmInfo.h"
#include "llvm/TargetParser/Triple.h"

using namespace llvm;

SymphonyPlusMCAsmInfo::SymphonyPlusMCAsmInfo(const Triple &TT) {
  CodePointerSize = 4; // 32-bit architecture
  CalleeSaveStackSlotSize = 4;
  IsLittleEndian = true;

  // ELF specific
  if (TT.isOSBinFormatELF()) {
    HasIdentDirective = true;
  }
}
