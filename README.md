# LLVM Symphony Plus 后端

Symphony Plus v1.2 CPU 架构的 LLVM 后端。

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
  - FLAGS (15): 标志寄存器，由 cmp 写入，由条件跳转读取
  - 注意：所有 ALU 指令均不产生 FLAGS（例如 `add` 的进位不会更新 FLAGS），FLAGS 只能由 `cmp` 写入
- 2 个 CSR 寄存器（iflags, iarg0）- 通过 csrr/csrw 指令以 4 位立即数索引访问
- 32 位定长指令
- 内存：64MiB 主存，16MiB 外存，16MiB 非易失性内存
- 中断/异常支持，包括定时器中断

### v1.2 变更

相对 v1.1 的主要更新（详见 `docs/change.log`）：

- **M 扩展**：新增 `mull`（取 32 位乘法低 32 位）、`mulh`（高 32 位）、`div`（除法）、`mod`（取余）指令
- **CPUID**：版本号更新为 `0x1200000F`，`cpuid` 返回的特性位包含"支持硬件 M 扩展"（bit3）

## 项目结构

```
.
├── CMakeLists.txt                    # 根目录 CMake 配置
├── README.md
├── docs/
│   ├── cpu.isa                      # ISA 规范
│   ├── change.log                   # ISA 更新日志
│   └── screen和keyboard使用.txt       # 显示和输入设备规格
└── lib/Target/SymPl/
    ├── CMakeLists.txt                # 目标 CMake 配置
    ├── SymPl.td              # 目标描述（TableGen）
    ├── SymPlRegisterInfo.td   # 寄存器定义
    ├── SymPl.h                # 目标头文件
    ├── SymPlTargetInfo.h/cpp # 目标注册
    ├── SymPlTargetMachine.h/cpp # 目标机器和 Pass 配置
    ├── SymPlRegisterInfo.h/cpp # 寄存器信息实现
    └── MCTargetDesc/
        ├── CMakeLists.txt            # MC 层 CMake
        ├── SymPlMCTargetDesc.h/cpp # MC 目标描述
        ├── SymPlMCAsmInfo.h/cpp    # 汇编信息
        ├── SymPlInstPrinter.h/cpp # 指令打印器
        ├── SymPlAsmBackend.h/cpp   # 汇编器后端
        └── SymPlMCCodeEmitter.h/cpp # 代码发射器
```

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
llc-14 -load=build/lib/LLVMSymPl.so -march=symphonyplus -filetype=asm input.ll -o output.asm
```

## 当前状态

- [x] 基础目标基础设施
- [x] 寄存器定义（GPR，保留寄存器）
- [x] MC 层（汇编器后端、代码发射器、指令打印器）
- [ ] 指令集编码（TableGen）
- [ ] 指令选择（ISel）
- [ ] 寄存器分配
- [ ] 代码生成 Pass
- [ ] 调用约定
- [ ] 指令调度

## 注意事项

- 作为 OOT（out-of-tree）插件构建 - 使用 `llc-14 -load` 加载
- ELF object writer 暂缓，目前使用汇编输出（`llc -filetype=asm`）
- CSR 寄存器通过 csrr/csrw 指令以立即数索引访问，不作为 TableGen 寄存器
- 只有 R1-R13 可被寄存器分配器分配；ZR、SP 和 FLAGS 为保留寄存器
