//===-- SymphonyPlus.td - SymphonyPlus Target Description ---------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// Target-independent interfaces (which TableGen can't produce).
//===----------------------------------------------------------------------===//

def SymphonyPlusInstrInfo : InstrInfo;
def SymphonyPlusRegisterInfo : RegisterInfo;
def SymphonyPlusFrameLowering : FrameLowering;

def SymphonyPlus : Target {
  let InstructionSet = SymphonyPlusInstrInfo;
  let RegisterInfo = SymphonyPlusRegisterInfo;
}

include "SymphonyPlusRegisterInfo.td"
