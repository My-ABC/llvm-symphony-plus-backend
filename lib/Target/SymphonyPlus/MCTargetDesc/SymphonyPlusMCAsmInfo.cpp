//===-- SymphonyPlusMCAsmInfo.cpp - SymphonyPlus 汇编属性 ------------===//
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
  CodePointerSize = 4; // 32 位架构
  CalleeSaveStackSlotSize = 4;
  IsLittleEndian = true;

  // ELF 特定设置
  if (TT.isOSBinFormatELF()) {
    HasIdentDirective = true;
  }
}
