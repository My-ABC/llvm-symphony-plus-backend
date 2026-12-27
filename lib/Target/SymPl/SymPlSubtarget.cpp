//===-- SymPlSubtarget.cpp - SymPl 子目标 -----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SymPlSubtarget.h"

using namespace llvm;

SymPlSubtarget::SymPlSubtarget(const Triple &TT, StringRef CPU,
                               StringRef TuneCPU, StringRef FS,
                               const TargetMachine &TM)
    : TargetSubtargetInfo(TT, CPU, TuneCPU, FS, {}, {}, nullptr, nullptr,
                          nullptr, nullptr, nullptr, nullptr),
      RegisterInfo(),
      InstrInfo(*this),
      TargetLowering(TM, *this) {}
