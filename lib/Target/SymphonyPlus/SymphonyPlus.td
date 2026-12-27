//===-- SymphonyPlus.td - SymphonyPlus 目标描述 ---------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// 目标无关接口（TableGen 无法生成）
//===----------------------------------------------------------------------===//

def SymphonyPlusInstrInfo : InstrInfo;
def SymphonyPlusRegisterInfo : RegisterInfo;
def SymphonyPlusFrameLowering : FrameLowering;

def SymphonyPlus : Target {
  let InstructionSet = SymphonyPlusInstrInfo;
  let RegisterInfo = SymphonyPlusRegisterInfo;
}

include "SymphonyPlusRegisterInfo.td"
