# LLVM Symphony Plus 后端

Symphony Plus v1.3.1 CPU 架构的 LLVM 后端。

## 依赖要求

> 已在 **WSL2 Ubuntu 24.04.1 LTS** 上验证，LLVM 14.0.6（`llvm-14-dev`）。

- **CMake**: >= 3.20.0
- **LLVM**: 14.0（需要完整的 LLVM 开发包，包括头文件和 CMake 配置）
- **C++ 编译器**: 支持 C++17 标准（如 GCC 7+, Clang 5+）
- **TableGen**: LLVM 的 TableGen 工具（随 LLVM 14 一起提供）

在 Ubuntu/Debian 系统上，可以通过以下命令安装依赖：

```bash
sudo apt-get install cmake g++ llvm-14-dev clang-14
```

## 架构概述

Symphony Plus 是一个 32 位 RISC 风格 CPU，具有：
- 16 个寄存器（ZR, R1-R13, SP, FLAGS）
  - ZR (0): 硬零寄存器，读出恒为 0，写入无效
  - R1-R13: 13 个可分配的通用寄存器
  - SP (14): 栈指针，保留给 FrameLowering 使用
  - FLAGS (15): 标志寄存器，由 cmp 和 ALU 指令写入，由条件跳转读取
  - 注意：v1.3 开始 ALU 指令会更新 FLAGS（bit0~2 由 cmp 更新，bit3 为 add 的进位标志）
- 2 个 CSR 寄存器（iflags, iarg0）- 通过 csrr/csrw 指令以 4 位立即数索引访问
- 32 位定长指令
- 内存：64MiB 主存，16MiB 外存，16MiB 非易失性内存
- 内存支持按字节寻址和非对齐访问；`load_8/load_16/load_32` 与
  `store_8/store_16/store_32` 不要求访问地址满足自然对齐
- SP 按字节寻址；栈向低地址增长，`push` 执行 sp -= 4，`pop` 执行 sp += 4，
  普通栈帧槽位按 4 字节对齐
- 中断/异常支持，包括定时器中断

### v1.3.1 变更

相对 v1.3 的主要更新（详见 `docs/change.log`）：

- **新增 adc 指令**：带进位加法指令，执行 `b + c + CY` 并将结果存入寄存器 a
- **CPUID 更新**：版本号更新为 `0x1300002F`，新增 bit5 表示支持 adc

### v1.3 变更

相对 v1.2 的主要更新（详见 `docs/change.log`）：

- **线路重构**：完全重构线路，现在线路非常好看
- **新增 kb_haskey 指令**：返回键盘缓冲区是否有按键
- **CPUID 更新**：版本号更新为 `0x1300001F`，新增 bit4 表示支持 kb_haskey
- **ALU flags 更新**：ALU 指令现在会更新 flags 寄存器（bit0~2 由 cmp 更新，bit3 为 add 的进位标志）

### v1.2 变更

相对 v1.1 的主要更新（详见 `docs/change.log`）：

- **M 扩展**：新增 `mull`（取 32 位乘法低 32 位）、`mulh`（高 32 位）、`div`（除法）、`mod`（取余）指令
- **CPUID**：版本号更新为 `0x1200000F`，`cpuid` 返回的特性位包含"支持硬件 M 扩展"（bit3）

## 项目结构

```
.
├── CMakeLists.txt                    # 根目录 CMake 配置：声明 llvm-sympl target，
│                                     #   挂接 lib/Target/SymPl 与 MCTargetDesc 子目录
├── LICENSE                           # MIT 许可证
├── PROGRESS.md                       # 开发进度追踪（已完成/缺口/下一步）
├── README.md
├── test/
│   ├── run_tests.sh                  # 测试运行器：llc-14 -load + FileCheck-14
│   ├── lit.cfg                       # llvm-lit 配置（可选）
│   └── codegen/                      # SelectionDAG 代码生成测试（.ll + CHECK）
│       ├── args.ll                   #   i32 参数 r1/r2、返回值 r1
│       ├── return.ll                 #   ret 常量 / ret 参数
│       ├── alu.ll                    #   寄存器型与立即数型 ALU
│       ├── i64.ll                    #   i64 参数/返回值（r1+r2 拆分）
│       ├── call.ll                   #   直接调用 CALLI + 隐式返回寄存器
│       ├── branch.ll                 #   无条件分支
│       ├── sext.ll                   #   sext 手动展开为 lsl+asr（硬件无 sext 指令）
│       └── small_types.ll            #   i8/i16 按 32 位槽位传参与返回
├── docs/
│   ├── cpu.isa                      # ISA 规范（指令编码、格式、数据伪指令）
│   ├── change.log                   # ISA 更新日志（v1.2–v1.3.1 变更记录）
│   ├── function-abi.txt             # 函数调用约定：参数 r1-r4→栈，返回 r1/r1+r2，
│   │                                #   r1/r2 调用者保存，r3-r13 被调用者保存
│   └── screen和keyboard使用.txt       # 显示和输入设备规格
└── lib/Target/SymPl/                  # LLVM Target 实现（OOT 插件 libLLVMSymPl.so）
    ├── CMakeLists.txt                # 目标 CMake：tblgen 规则 + 源文件列表
    │
    │   ── TableGen 描述 ──
    ├── SymPl.td                      # 目标顶层描述：include 各 .td、声明 Target
    ├── SymPlRegisterInfo.td          # 寄存器定义：ZR/R1-R13/SP/FLAGS、GPRRegClass
    ├── SymPlInstrInfo.td             # 指令定义与编码（约 680 行）：ALU/MOV/CALL/
    │                                #   分支等 + SDNode（RET_FLAG/CALL）+ Pat 选择模式
    │
    │   ── CodeGen 核心 ──
    ├── SymPl.h                       # 公共头：LLVMInitializeSymPlTarget* 声明、
    │                                #   march 名 "symphonyplus"
    ├── SymPlTargetInfo.h/cpp         # Target 注册：TargetRegistry::RegisterTarget，
    │                                #   创建 SymPlTargetMachine
    ├── SymPlTargetMachine.h/cpp      # TargetMachine：持有 Subtarget，PassConfig
    │                                #   接入 createSymPlISelDag；含 dlopen 静态
    │                                #   初始化器使 llc -load 自动注册
    ├── SymPlSubtarget.h/cpp          # TargetSubtargetInfo：聚合 InstrInfo/
    │                                #   RegisterInfo/TargetLowering/
    │                                #   SelectionDAGInfo/FrameLowering
    ├── SymPlInstrInfo.h/cpp          # TargetInstrInfo：copyPhysReg、
    │                                #   analyzeBranch、isLoadFromStackSlot 等
    ├── SymPlRegisterInfo.h/cpp       # TargetRegisterInfo：callee-saved 集合、
    │                                #   栈帧寄存器、getCalleeSavedRegs
    ├── SymPlTargetLowering.h/cpp     # TargetLowering + SymPlISD::NodeType：
    │                                #   LowerFormalArguments/LowerReturn/LowerCall
    │                                #   按 function-abi.txt 实现；含
    │                                #   computeRegisterProperties（关键初始化）
    ├── SymPlFrameLowering.h/cpp      # TargetFrameLowering 骨架（prologue/
    │                                #   epilogue 待实现）
    ├── SymPlSelectionDAGInfo.h       # SelectionDAGTargetInfo 最小子类
    ├── SymPlISelDAGToDAG.h/cpp       # DAGToDAG 指令选择器：内联
    │                                #   SymPlGenDAGISel.inc 生成的模式匹配器
    └── SymPlAsmPrinter.h/cpp         # AsmPrinter：emit 函数汇编输出

    └── MCTargetDesc/                  # MC（Machine Code）层：汇编器/目标文件输出
        ├── SymPlMCTargetDesc.h/cpp   # createMCInstrInfo/MCRegisterInfo/
        │                            #   MCSubtargetInfo 工厂，注册 MC 层
        ├── SymPlMCAsmInfo.h/cpp      # MCAsmInfo：注释符、大端、ELF 属性
        ├── SymPlInstPrinter.h/cpp    # MCInstPrinter：指令→汇编文本
        │                            #   （当前占位：输出 <instruction>）
        ├── SymPlAsmBackend.h/cpp     # MCAsmBackend：fixup、section flags、
        │                            #   createObjectWriter（ELF object writer，
        │                            #   e_machine 暂用 EM_NONE）
        └── SymPlMCCodeEmitter.h/cpp  # MCCodeEmitter：指令→机器码编码
                                     #   （当前占位）
```

生成的 TableGen 产物在 `build/lib/Target/SymPl/gen/`（不入库）：`SymPlGenInstrInfo.inc`、`SymPlGenRegisterInfo.inc`、`SymPlGenSubtargetInfo.inc`、`SymPlGenDAGISel.inc`。

## 构建说明（OOT 插件）

```bash
mkdir build && cd build
cmake -DLLVM_DIR=/usr/lib/llvm-14/cmake ..
make
```

这将把后端构建为共享库插件（`libLLVMSymPl.so`）。

## 使用方法

使用 llc 加载插件：

```bash
llc-14 -load=build/lib/Target/SymPl/libLLVMSymPl.so -march=symphonyplus -filetype=asm input.ll -o output.asm
```

## 测试

构建插件后运行：

```bash
./test/run_tests.sh
```

测试使用 `-print-after=finalize-isel` 输出 MIR 并用 `FileCheck-14` 校验（汇编打印器尚未实现，因此不检查 `.s` 文本）。也可以用 `llvm-lit test/`（需安装 lit）。

## 当前状态

- [x] 基础目标基础设施（Target 注册、Subtarget、TargetMachine）
- [x] 寄存器定义（GPR，保留寄存器）
- [x] TableGen 指令定义与编码字段
- [x] SelectionDAG 指令选择（DAGToDAG ISel）：ALU/MOV/RET/CALL 已可选
- [x] 调用约定 lowering（`docs/function-abi.txt`）：参数/返回已验证
- [x] 寄存器分配前端（COPY 发射、live-in/out 正常）
- [x] i32/i16/i8 load/store 与静态栈对象（alloca）ISel 模式
- [x] Prologue/Epilogue 基础实现（栈分配、callee-saved push/pop）
- [ ] brcond/cmp/setcc 等剩余 ISel 模式
- [ ] 栈传参（>4 参数）
- [ ] 指令打印器与代码发射器正式实现（当前占位）
- [ ] ELF `e_machine` 定义
- [ ] 指令调度

## 注意事项

- 作为 OOT（out-of-tree）插件构建 - 使用 `llc-14 -load` 加载
- ELF object writer 暂缓，目前使用汇编输出（`llc -filetype=asm`）
- CSR 寄存器通过 csrr/csrw 指令以立即数索引访问，不作为 TableGen 寄存器
- 只有 R1-R13 可被寄存器分配器分配；ZR、SP 和 FLAGS 为保留寄存器
- v1.3 中 ALU 指令会更新 FLAGS 寄存器（bit0~2 由 cmp 更新，bit3 为 add 的进位标志），TableGen 已添加相应的 `Defs = [FLAGS]` 声明
