# SymPl LLVM 后端开发进度

> 更新日期：当前工作区状态。目标：为 SymPl（Symphony Plus）32 位大端架构编写 LLVM 14 out-of-tree 后端，最终可用 `llc -load` 产出机器码。

## 总体状态：SelectionDAG ISel 已打通，代码生成可用

`llc-14 -load=build/lib/Target/SymPl/libLLVMSymPl.so -march=symphonyplus -filetype=asm test.ll` 可从 IR 走到正确 MIR。实测 `add(i32,i32)` 输出：

```
%1:gpr = COPY $r2        ; 参数 b
%0:gpr = COPY $r1        ; 参数 a
%2:gpr = ADDrr %0, %1    ; add
$r1 = COPY %2            ; 返回值 -> r1
RETI
```

## 已完成

- **TableGen 骨架**：`SymPl.td` / `SymPlRegisterInfo.td` / `SymPlInstrInfo.td`（约 680 行指令定义），CMake 接入 `llvm-tblgen-14`，生成 `SymPlGen{InstrInfo,RegisterInfo,SubtargetInfo,DAGISel}.inc`
- **`SymPlDAGToDAGISel`**：继承 `SelectionDAGISel`，内联 `SymPlGenDAGISel.inc`，`PassConfig::addInstSelector` 已接入
- **TargetLowering**（`docs/function-abi.txt` ABI）：
  - 参数：r1–r4 寄存器，其后栈（每槽 32 位）；i64 由 SelectionDAG 自动拆成两个 i32 part
  - 返回：i32→r1，i64→r1(高)+r2(低)；r1/r2 调用者保存，r3–r13 被调用者保存
  - `LowerFormalArguments` / `LowerReturn` / `LowerCall` / `CanLowerReturn` 已实现；栈传参（>4 参数）暂 `report_fatal_error`
- **关键修复**：`TargetLowering` 构造必须调 `computeRegisterProperties(STI.getRegisterInfo())`，否则 `RegisterTypeForVT` 全为 INVALID，`MVT::getSizeInBits` switch 越界导致 SIGSEGV（曾在 `.rodata` 跳转表崩溃）
- **插件加载**：库内静态初始化器在 `dlopen` 时自动调 `LLVMInitializeSymPlTarget`，`llc -load` 可用
- **MC 层最小可用**：`SymPlAsmPrinter` 已注册；`SymPlAsmBackend` 实现了 `createObjectWriter`（`MCELFObjectTargetWriter` 子类，`EM_NONE` 占位）；MCAsmInfo/MCRegInfo/MCInstrInfo/MCSubtargetInfo 接口补齐
- **`copyPhysReg`**：COPY 机器指令发射正常（`$r1 = COPY %2`）
- **LICENSE**：MIT
- **README**：v1.3 更新 ALU flags 语义——ALU 指令会更新 FLAGS（bit0~2 由 cmp 更新，bit3 为 add 的进位标志）
- **v1.3.1**：新增 adc 指令（带进位加法），CPUID 更新到 0x1300002F
- **ALU flags 更新逻辑**：在 TableGen 中为 ALU 指令添加 `Defs = [FLAGS]`，为 adc 指令添加 `Uses = [FLAGS]`，使寄存器分配器正确处理 FLAGS 依赖
- **栈操作**：已实现静态 `alloca`、i8/i16/i32 load/store、栈帧分配/释放，以及 callee-saved 寄存器的 push/pop 序言收尾
- **Struct 参数**：LLVM 自动按字段展开为连续 i32 槽位；前四槽使用 r1-r4，第五及后续槽使用 SP 相对栈参数位置
- **非对齐访问**：机器支持按字节寻址和非对齐 load/store；SP 以字节为地址单位，栈向低地址增长，push 执行 sp -= 4，pop 执行 sp += 4，栈帧槽位仍按 4 字节对齐

## 未完成 / 已知缺口

1. **ISel 模式缺口**：`select`/`icmp`/`setcc`、i64 相关模式未写 → `Cannot select`
2. **栈传参**：call/args 超过 4 个寄存器参数时直接 fatal error
3. **栈帧**：静态栈对象、load/store 和 prologue/epilogue 已实现；超过 16 位的大型帧偏移仍需进一步拆分验证
4. **条件分支**：`insertBranch` 仅处理无条件 JMPI；`analyzeBranch`/`removeBranch`/`copyPhysReg` 条件路径待补
5. **MC 层占位**：`SymPlInstPrinter::printInst` 输出 `<instruction>`；`SymPlMCCodeEmitter` 未实现真实编码；ELF `e_machine` 未定（ISA 文档未定义，暂用 `EM_NONE`）
6. **ABI 细节未实测**：i64 参数/返回值拆分、varargs、byval、sret

## 建议下一步顺序

1. 完善大型栈帧偏移、动态栈和被调用者保存寄存器的边界验证
2. load/store + brcond/cmp/setcc 的 ISel 模式
3. InstPrinter / CodeEmitter 正式实现（按 `docs/cpu.isa` 编码格式）
4. 栈传参与 i64 ABI 实测
