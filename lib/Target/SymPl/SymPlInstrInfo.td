//===-- SymPlInstrInfo.td - SymPl 指令定义 ----------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// 编码格式（32 位定长，大端序）：
//   Inst{31-24} = 操作码
//   寄存器字段为 4 bit，位置因指令格式而异
//   立即数格式：低 16 位为 imm16；ecall 立即数在低 8 位
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// 基础类
//===----------------------------------------------------------------------===//

class SymPlInst<bits<8> op> : Instruction {
  let Namespace = "SymPl";
  let Size = 4;
  bits<32> Inst;
  let Inst{31-24} = op;
}

//===----------------------------------------------------------------------===//
// SelectionDAG 类型描述与 SymPl 专用节点
//===----------------------------------------------------------------------===//

def SDT_SymPlCall : SDTypeProfile<0, -1, [SDTCisVT<0, iPTR>]>;

def SymPlretflag : SDNode<"SymPlISD::RET_FLAG", SDTNone,
                           [SDNPHasChain, SDNPOptInGlue, SDNPVariadic]>;
def SymPlcall    : SDNode<"SymPlISD::CALL", SDT_SymPlCall,
                           [SDNPHasChain, SDNPOutGlue, SDNPOptInGlue,
                            SDNPVariadic]>;

// 16 位无符号/有符号立即数操作数（编码占 Inst{15-0}）
def imm16 : Operand<i32>, ImmLeaf<i32,
    [{ return isInt<16>(Imm) || isUInt<16>(Imm); }]> {
  let OperandType = "OPERAND_IMMEDIATE";
}

// 寄存器三操作数 ALU：a@23-20(目标), b@19-16, c@11-8
class SymPlALURR<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> a;
  bits<4> b;
  bits<4> c;
  let Inst{23-20} = a;
  let Inst{19-16} = b;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = c;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins GPR:$b, GPR:$c);
  let Defs = [FLAGS];
}

// 寄存器 + 16 位立即数 ALU：a@23-20(目标), b@19-16, imm@15-0
class SymPlALURI<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> a;
  bits<4> b;
  bits<16> imm;
  let Inst{23-20} = a;
  let Inst{19-16} = b;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins GPR:$b, imm16:$imm);
  let Defs = [FLAGS];
}

// mov / neg / not：与 ALU 同编码，但中间字段 {19-16} 固定为 0（ZR）
class SymPlMovRR<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> a;
  bits<4> b;
  let Inst{23-20} = a;
  let Inst{19-16} = 0b0000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = b;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins GPR:$b);
}

class SymPlMovRI<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> a;
  bits<16> imm;
  let Inst{23-20} = a;
  let Inst{19-16} = 0b0000;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins imm16:$imm);
}

// neg：{19-16} 固定为 0（ZR），等价于 sub $a, zr, $b / sub $a, zr, $imm
class SymPlNegR<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> a;
  bits<4> b;
  let Inst{23-20} = a;
  let Inst{19-16} = 0b0000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = b;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins GPR:$b);
}

class SymPlNegI<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> a;
  bits<16> imm;
  let Inst{23-20} = a;
  let Inst{19-16} = 0b0000;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins imm16:$imm);
}

// cmp：无显式目标操作数，{23-20} 固定为 1111(FLAGS)
class SymPlCmpR<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> lhs;
  bits<4> rhs;
  let Inst{23-20} = 0b1111;
  let Inst{19-16} = lhs;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = rhs;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$lhs, GPR:$rhs);
  let hasSideEffects = 1;
}

class SymPlCmpI<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> lhs;
  bits<16> imm;
  let Inst{23-20} = 0b1111;
  let Inst{19-16} = lhs;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$lhs, imm16:$imm);
  let hasSideEffects = 1;
}

// 一元读设备类：d@23-20
class SymPlReadDev<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> d;
  let Inst{23-20} = d;
  let Inst{19-16} = 0b0000;
  let Inst{15-8}  = 0b00000000;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$d);
  let InOperandList = (ins);
  let hasSideEffects = 1;
}

// 加载（寄存器地址）：d@23-20(目标), a@11-8(地址寄存器)
class SymPlLoadR<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> d;
  bits<4> a;
  let Inst{23-20} = d;
  let Inst{19-16} = 0b0000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$d);
  let InOperandList = (ins GPRWithSP:$a);
  let mayLoad = 1;
}

// 加载（立即数地址）：d@23-20(目标), imm@15-0
class SymPlLoadI<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> d;
  bits<16> imm;
  let Inst{23-20} = d;
  let Inst{19-16} = 0b0000;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs GPR:$d);
  let InOperandList = (ins imm16:$imm);
  let mayLoad = 1;
}

// 存储（寄存器地址）：v@19-16(值), a@11-8(地址寄存器)
class SymPlStoreR<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> v;
  bits<4> a;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = v;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = asm;
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$v, GPRWithSP:$a);
  let mayStore = 1;
}

// 存储（立即数地址）：v@19-16(值), imm@15-0
class SymPlStoreI<bits<8> op, string asm> : SymPlInst<op> {
  bits<4> v;
  bits<16> imm;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = v;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$v, imm16:$imm);
  let mayStore = 1;
}

// 立即数跳转类：{23-16} 固定 00001111, imm@15-0
class SymPlJmpImm<bits<8> op, string asm> : SymPlInst<op> {
  bits<16> imm;
  let Inst{23-16} = 0b00001111;
  let Inst{15-0}  = imm;
  let AsmString = asm;
  let OutOperandList = (outs);
  let InOperandList = (ins i32imm:$imm);
  let isBranch = 1;
  let isTerminator = 1;
}

//===----------------------------------------------------------------------===//
// 伪指令（LLVM 内部使用）
//===----------------------------------------------------------------------===//

class SymPlPseudo<string asm, dag outs, dag ins> : Instruction {
  let Namespace = "SymPl";
  let Size = 0;
  let isPseudo = 1;
  let AsmString = asm;
  let OutOperandList = outs;
  let InOperandList = ins;
}

// PHI 与 COPY 使用 Target.td 中定义的标准伪指令（TargetOpcode::PHI/COPY）

def BRANCH : SymPlPseudo<"jmp $target", (outs), (ins i32imm:$target)> {
  let isBranch = 1;
  let isTerminator = 1;
}

def RETP : SymPlPseudo<"ret", (outs), (ins)> {
  let isReturn = 1;
  let isTerminator = 1;
}

def CALLP : SymPlPseudo<"call $target", (outs), (ins i32imm:$target)> {
  let isCall = 1;
}

//===----------------------------------------------------------------------===//
// 基础指令
//===----------------------------------------------------------------------===//

def NOP : SymPlInst<0x00> {
  let Inst{23-0} = 0b000000000000000000000000;
  let AsmString = "nop";
  let OutOperandList = (outs);
  let InOperandList = (ins);
}

def MOVRR : SymPlMovRR<0x21, "mov $a, $b">;
def MOVRI : SymPlMovRI<0x31, "mov $a, $imm">;

//===----------------------------------------------------------------------===//
// ALU 指令（寄存器形式）
//===----------------------------------------------------------------------===//

def NANDrr : SymPlALURR<0x20, "nand $a, $b, $c">;
def ORrr   : SymPlALURR<0x21, "or $a, $b, $c">;
def ANDrr  : SymPlALURR<0x22, "and $a, $b, $c">;
def NORrr  : SymPlALURR<0x23, "nor $a, $b, $c">;
def ADDrr  : SymPlALURR<0x24, "add $a, $b, $c">;
def SUBrr  : SymPlALURR<0x25, "sub $a, $b, $c">;
def XORrr  : SymPlALURR<0x26, "xor $a, $b, $c">;
def LSLrr  : SymPlALURR<0x27, "lsl $a, $b, $c">;
def LSRrr  : SymPlALURR<0x28, "lsr $a, $b, $c">;
def ASRrr  : SymPlALURR<0x29, "asr $a, $b, $c">;
def MULLrr : SymPlALURR<0x2B, "mull $a, $b, $c">;
def MULHrr : SymPlALURR<0x2C, "mulh $a, $b, $c">;
def DIVrr  : SymPlALURR<0x2D, "div $a, $b, $c">;
def MODrr  : SymPlALURR<0x2E, "mod $a, $b, $c">;
def ADCrr  : SymPlALURR<0x2F, "adc $a, $b, $c"> {
  let Uses = [FLAGS];  // adc 读取进位标志
}

//===----------------------------------------------------------------------===//
// ALU 指令（立即数形式）
//===----------------------------------------------------------------------===//

def ORri   : SymPlALURI<0x31, "or $a, $b, $imm">;
def ANDri  : SymPlALURI<0x32, "and $a, $b, $imm">;
def NORri  : SymPlALURI<0x33, "nor $a, $b, $imm">;
def ADDri  : SymPlALURI<0x34, "add $a, $b, $imm">;
def SUBri  : SymPlALURI<0x35, "sub $a, $b, $imm">;
def XORri  : SymPlALURI<0x36, "xor $a, $b, $imm">;
def LSLri  : SymPlALURI<0x37, "lsl $a, $b, $imm">;
def LSRri  : SymPlALURI<0x38, "lsr $a, $b, $imm">;
def ASRri  : SymPlALURI<0x39, "asr $a, $b, $imm">;
def MULLri : SymPlALURI<0x3B, "mull $a, $b, $imm">;
def MULHri : SymPlALURI<0x3C, "mulh $a, $b, $imm">;
def DIVri  : SymPlALURI<0x3D, "div $a, $b, $imm">;
def MODri  : SymPlALURI<0x3E, "mod $a, $b, $imm">;
def ADCri  : SymPlALURI<0x3F, "adc $a, $b, $imm"> {
  let Uses = [FLAGS];  // adc 读取进位标志
}

//===----------------------------------------------------------------------===//
// cmp / neg / not
//===----------------------------------------------------------------------===//

def CMPrr : SymPlCmpR<0x2A, "cmp $lhs, $rhs">;
def CMPri : SymPlCmpI<0x3A, "cmp $lhs, $imm">;

def NEGRR : SymPlNegR<0x25, "neg $a, $b">;
def NEGri : SymPlNegI<0x35, "neg $a, $imm">;
def NOTRR : SymPlMovRR<0x23, "not $a, $b">;
def NOTri : SymPlMovRI<0x33, "not $a, $imm">;

//===----------------------------------------------------------------------===//
// 跳转与调用
//===----------------------------------------------------------------------===//

def JMPR  : SymPlInst<0x48> {
  bits<4> a;
  let Inst{23-16} = 0b00001111;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "jmp $a";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a);
  let isBranch = 1;
  let isIndirectBranch = 1;
  let isTerminator = 1;
}

def JMPI  : SymPlJmpImm<0x58, "jmp $imm">;

def JEI   : SymPlJmpImm<0x51, "je $imm">;
def JNEI  : SymPlJmpImm<0x59, "jne $imm">;
def JBI   : SymPlJmpImm<0x52, "jb $imm">;
def JAEI  : SymPlJmpImm<0x5A, "jae $imm">;
def JBEI  : SymPlJmpImm<0x53, "jbe $imm">;
def JAI   : SymPlJmpImm<0x5B, "ja $imm">;
def JLI   : SymPlJmpImm<0x54, "jl $imm">;
def JGEI  : SymPlJmpImm<0x5C, "jge $imm">;
def JLEI  : SymPlJmpImm<0x55, "jle $imm">;
def JGI   : SymPlJmpImm<0x5D, "jg $imm">;

def CALLR : SymPlInst<0x6C> {
  bits<4> a;
  let Inst{23-16} = 0b00000000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "call $a";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a);
  let isCall = 1;
}

def CALLI : SymPlInst<0x7C> {
  bits<16> imm;
  let Inst{23-16} = 0b00000000;
  let Inst{15-0}  = imm;
  let AsmString = "call $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins i32imm:$imm);
  let isCall = 1;
}

def RETI  : SymPlInst<0x6D> {
  let Inst{23-0} = 0b000000000000000000000000;
  let AsmString = "ret";
  let OutOperandList = (outs);
  let InOperandList = (ins);
  let isReturn = 1;
  let isTerminator = 1;
}

//===----------------------------------------------------------------------===//
// 栈操作
//===----------------------------------------------------------------------===//

def PUSHR : SymPlInst<0x6A> {
  bits<4> a;
  let Inst{23-16} = 0b00000000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "push $a";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a);
}

def PUSHI : SymPlInst<0x7A> {
  bits<16> imm;
  let Inst{23-16} = 0b00000000;
  let Inst{15-0}  = imm;
  let AsmString = "push $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins imm16:$imm);
}

def POP   : SymPlInst<0x6B> {
  bits<4> a;
  let Inst{23-20} = a;
  let Inst{19-0}  = 0b00000000000000000000;
  let AsmString = "pop $a";
  let OutOperandList = (outs GPR:$a);
  let InOperandList = (ins);
  let mayLoad = 1;
}

//===----------------------------------------------------------------------===//
// 主存/外存/非易失存储 加载与存储
//===----------------------------------------------------------------------===//

def LOAD8_R  : SymPlLoadR<0x60, "load_8 $d, [$a]">;
def LOAD8_I  : SymPlLoadI<0x70, "load_8 $d, [$imm]">;
def LOAD16_R : SymPlLoadR<0x61, "load_16 $d, [$a]">;
def LOAD16_I : SymPlLoadI<0x71, "load_16 $d, [$imm]">;
def LOAD32_R : SymPlLoadR<0x62, "load_32 $d, [$a]">;
def LOAD32_I : SymPlLoadI<0x72, "load_32 $d, [$imm]">;
def PLOAD1_R : SymPlLoadR<0x63, "pload1 $d, [$a]">;
def PLOAD1_I : SymPlLoadI<0x73, "pload1 $d, [$imm]">;
def PLOAD2_R : SymPlLoadR<0x68, "pload2 $d, [$a]">;
def PLOAD2_I : SymPlLoadI<0x78, "pload2 $d, [$imm]">;

def STORE8_R  : SymPlStoreR<0x64, "store_8 [$a], $v">;
def STORE8_I  : SymPlStoreI<0x74, "store_8 [$imm], $v">;
def STORE16_R : SymPlStoreR<0x65, "store_16 [$a], $v">;
def STORE16_I : SymPlStoreI<0x75, "store_16 [$imm], $v">;
def STORE32_R : SymPlStoreR<0x66, "store_32 [$a], $v">;
def STORE32_I : SymPlStoreI<0x76, "store_32 [$imm], $v">;
def PSTORE1_R : SymPlStoreR<0x67, "pstore1 [$a], $v">;
def PSTORE1_I : SymPlStoreI<0x77, "pstore1 [$imm], $v">;
def PSTORE2_R : SymPlStoreR<0x69, "pstore2 [$a], $v">;
def PSTORE2_I : SymPlStoreI<0x79, "pstore2 [$imm], $v">;

//===----------------------------------------------------------------------===//
// 设备与系统指令
//===----------------------------------------------------------------------===//

def IN        : SymPlReadDev<0x01, "in $d">;
def OUT_R     : SymPlInst<0x02> {
  bits<4> v;
  let Inst{23-16} = 0b00000000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = v;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "out $v";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$v);
  let hasSideEffects = 1;
}
def OUT_I     : SymPlInst<0x12> {
  bits<16> imm;
  let Inst{23-16} = 0b00000000;
  let Inst{15-0}  = imm;
  let AsmString = "out $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins imm16:$imm);
  let hasSideEffects = 1;
}

def SCREEN1_R : SymPlInst<0x03> {
  bits<4> a;
  bits<4> b;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = a;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = b;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "screen1 $a, $b";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a, GPR:$b);
  let hasSideEffects = 1;
}
def SCREEN1_I : SymPlInst<0x13> {
  bits<4> a;
  bits<16> imm;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = a;
  let Inst{15-0}  = imm;
  let AsmString = "screen1 $a, $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a, imm16:$imm);
  let hasSideEffects = 1;
}

def READEVENT : SymPlReadDev<0x04, "read_event $d">;

def SETEVENTS_R : SymPlInst<0x05> {
  bits<4> a;
  let Inst{23-16} = 0b00000000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "set_events $a";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a);
  let hasSideEffects = 1;
}
def SETEVENTS_I : SymPlInst<0x15> {
  bits<16> imm;
  let Inst{23-16} = 0b00000000;
  let Inst{15-0}  = imm;
  let AsmString = "set_events $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins imm16:$imm);
  let hasSideEffects = 1;
}

def TIME0 : SymPlReadDev<0x06, "time_0 $d">;
def TIME1 : SymPlReadDev<0x07, "time_1 $d">;
def COUNTER : SymPlReadDev<0x08, "counter $d">;

def SCREEN2_R : SymPlInst<0x09> {
  bits<4> a;
  bits<4> b;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = a;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = b;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "screen2 $a, $b";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a, GPR:$b);
  let hasSideEffects = 1;
}
def SCREEN2_I : SymPlInst<0x19> {
  bits<4> a;
  bits<16> imm;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = a;
  let Inst{15-0}  = imm;
  let AsmString = "screen2 $a, $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$a, imm16:$imm);
  let hasSideEffects = 1;
}

def CPUID : SymPlReadDev<0x0A, "cpuid $d">;

//===----------------------------------------------------------------------===//
// 中断与异常
//===----------------------------------------------------------------------===//

def ERET : SymPlInst<0x80> {
  let Inst{23-0} = 0b000000000000000000000000;
  let AsmString = "eret";
  let OutOperandList = (outs);
  let InOperandList = (ins);
  let isReturn = 1;
  let isTerminator = 1;
  let hasSideEffects = 1;
}

def ESET_R : SymPlInst<0x81> {
  bits<4> idx;
  bits<4> a;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = idx;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = a;
  let Inst{7-0}   = 0b00000000;
  let AsmString = "eset $idx, $a";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$idx, GPR:$a);
  let hasSideEffects = 1;
}
def ESET_I : SymPlInst<0x91> {
  bits<4> idx;
  bits<16> imm;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = idx;
  let Inst{15-0}  = imm;
  let AsmString = "eset $idx, $imm";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$idx, imm16:$imm);
  let hasSideEffects = 1;
}

def ECALL_R : SymPlInst<0x82> {
  bits<4> idx;
  let Inst{23-16} = 0b00000000;
  let Inst{15-12} = 0b0000;
  let Inst{11-8}  = idx;
  let Inst{7-4}   = 0b0000;
  let Inst{3-0}   = 0b0000;
  let AsmString = "ecall $idx";
  let OutOperandList = (outs);
  let InOperandList = (ins GPR:$idx);
  let hasSideEffects = 1;
}
def ECALL_I : SymPlInst<0x92> {
  bits<8> idx;
  let Inst{23-16} = 0b00000000;
  let Inst{15-8}  = 0b00000000;
  let Inst{7-0}   = idx;
  let AsmString = "ecall $idx";
  let OutOperandList = (outs);
  let InOperandList = (ins i8imm:$idx);
  let hasSideEffects = 1;
}

def EBREAK : SymPlInst<0x92> {
  let Inst{23-8}  = 0b0000000000000000;
  let Inst{7-0}   = 0b00000011;
  let AsmString = "ebreak";
  let OutOperandList = (outs);
  let InOperandList = (ins);
  let hasSideEffects = 1;
}

def CSRR : SymPlInst<0xB0> {
  bits<4> d;
  bits<4> csr;
  let Inst{23-20} = d;
  let Inst{19-16} = 0b0000;
  let Inst{15-4}  = 0b000000000000;
  let Inst{3-0}   = csr;
  let AsmString = "csrr $d, $csr";
  let OutOperandList = (outs GPR:$d);
  let InOperandList = (ins i8imm:$csr);
  let hasSideEffects = 1;
}
def CSRW : SymPlInst<0xB1> {
  bits<4> v;
  bits<4> csr;
  let Inst{23-20} = 0b0000;
  let Inst{19-16} = v;
  let Inst{15-4}  = 0b000000000000;
  let Inst{3-0}   = csr;
  let AsmString = "csrw $csr, $v";
  let OutOperandList = (outs);
  let InOperandList = (ins i8imm:$csr, GPR:$v);
  let hasSideEffects = 1;
}

//===----------------------------------------------------------------------===//
// SelectionDAG patterns（最小集合）
//===----------------------------------------------------------------------===//

def : Pat<(imm16:$imm), (MOVRI imm16:$imm)>;

def : Pat<(add GPR:$b, GPR:$c), (ADDrr GPR:$b, GPR:$c)>;
def : Pat<(sub GPR:$b, GPR:$c), (SUBrr GPR:$b, GPR:$c)>;
def : Pat<(and GPR:$b, GPR:$c), (ANDrr GPR:$b, GPR:$c)>;
def : Pat<(or  GPR:$b, GPR:$c), (ORrr  GPR:$b, GPR:$c)>;
def : Pat<(xor GPR:$b, GPR:$c), (XORrr GPR:$b, GPR:$c)>;
def : Pat<(shl GPR:$b, GPR:$c), (LSLrr GPR:$b, GPR:$c)>;
def : Pat<(srl GPR:$b, GPR:$c), (LSRrr GPR:$b, GPR:$c)>;
def : Pat<(sra GPR:$b, GPR:$c), (ASRrr GPR:$b, GPR:$c)>;
def : Pat<(mul GPR:$b, GPR:$c), (MULLrr GPR:$b, GPR:$c)>;
def : Pat<(udiv GPR:$b, GPR:$c), (DIVrr GPR:$b, GPR:$c)>;
def : Pat<(urem GPR:$b, GPR:$c), (MODrr GPR:$b, GPR:$c)>;

def : Pat<(add GPR:$b, imm16:$imm), (ADDri GPR:$b, imm16:$imm)>;
def : Pat<(sub GPR:$b, imm16:$imm), (SUBri GPR:$b, imm16:$imm)>;
def : Pat<(and GPR:$b, imm16:$imm), (ANDri GPR:$b, imm16:$imm)>;
def : Pat<(or  GPR:$b, imm16:$imm), (ORri  GPR:$b, imm16:$imm)>;
def : Pat<(xor GPR:$b, imm16:$imm), (XORri GPR:$b, imm16:$imm)>;
def : Pat<(shl GPR:$b, imm16:$imm), (LSLri GPR:$b, imm16:$imm)>;
def : Pat<(srl GPR:$b, imm16:$imm), (LSRri GPR:$b, imm16:$imm)>;
def : Pat<(sra GPR:$b, imm16:$imm), (ASRri GPR:$b, imm16:$imm)>;
def : Pat<(mul GPR:$b, imm16:$imm), (MULLri GPR:$b, imm16:$imm)>;
def : Pat<(udiv GPR:$b, imm16:$imm), (DIVri GPR:$b, imm16:$imm)>;
def : Pat<(urem GPR:$b, imm16:$imm), (MODri GPR:$b, imm16:$imm)>;

def : Pat<(i32 (load GPRWithSP:$a)), (LOAD32_R GPRWithSP:$a)>;
def : Pat<(i16 (load GPRWithSP:$a)), (LOAD16_R GPRWithSP:$a)>;
def : Pat<(i8 (load GPRWithSP:$a)), (LOAD8_R GPRWithSP:$a)>;

def : Pat<(store GPR:$v, GPRWithSP:$a), (STORE32_R GPR:$v, GPRWithSP:$a)>;
def : Pat<(truncstorei16 GPR:$v, GPRWithSP:$a),
          (STORE16_R GPR:$v, GPRWithSP:$a)>;
def : Pat<(truncstorei8 GPR:$v, GPRWithSP:$a),
          (STORE8_R GPR:$v, GPRWithSP:$a)>;

def : Pat<(SymPlretflag), (RETI)>;

def : Pat<(SymPlcall imm16:$imm), (CALLI imm16:$imm)>;
def : Pat<(SymPlcall GPR:$a), (CALLR GPR:$a)>;
def : Pat<(SymPlcall (i32 tglobaladdr:$dst)), (CALLI tglobaladdr:$dst)>;
def : Pat<(SymPlcall (i32 texternalsym:$dst)), (CALLI texternalsym:$dst)>;
