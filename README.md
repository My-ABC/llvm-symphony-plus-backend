# LLVM Symphony Plus Backend

LLVM backend for Symphony Plus v1.1 CPU architecture.

## Architecture Overview

Symphony Plus is a 32-bit RISC-style CPU with:
- 16 registers (ZR, R1-R13, SP, FLAGS)
  - ZR (0): Hard zero register, reads as 0, writes ignored
  - R1-R13: 13 allocatable general-purpose registers
  - SP (14): Stack pointer, reserved for FrameLowering
  - FLAGS (15): Flags register, written by cmp, read by conditional jumps
- 2 CSR registers (iflags, iarg0) - accessed via csrr/csrw with 4-bit immediate indices
- 32-bit fixed-length instructions
- Memory: 64MiB main, 16MiB external, 16MiB non-volatile
- Interrupt/exception support with timer interrupt

## Project Structure

```
.
├── CMakeLists.txt                    # Root CMake configuration
├── README.md
├── cpu.isa                          # ISA specification
├── change.log                       # v1.1 changelog
└── lib/Target/SymphonyPlus/
    ├── CMakeLists.txt                # Target CMake configuration
    ├── SymphonyPlus.td              # Target description (TableGen)
    ├── SymphonyPlusRegisterInfo.td   # Register definitions
    ├── SymphonyPlus.h                # Target header
    ├── SymphonyPlusTargetInfo.h/cpp # Target registration
    ├── SymphonyPlusTargetMachine.h/cpp # Target machine and pass config
    ├── SymphonyPlusRegisterInfo.h/cpp # Register info implementation
    └── MCTargetDesc/
        ├── CMakeLists.txt            # MC layer CMake
        ├── SymphonyPlusMCTargetDesc.h/cpp # MC target description
        ├── SymphonyPlusMCAsmInfo.h/cpp    # Assembly info
        ├── SymphonyPlusInstPrinter.h/cpp # Instruction printer
        ├── SymphonyPlusAsmBackend.h/cpp   # Assembler backend
        └── SymphonyPlusMCCodeEmitter.h/cpp # Code emitter
```

## Build Instructions (OOT Plugin)

```bash
mkdir build && cd build
cmake -DLLVM_DIR=/usr/lib/llvm-14/cmake ..
make
```

This will build the backend as a shared library plugin (`libLLVMSymphonyPlus.so`).

## Usage

Load the plugin with llc:

```bash
llc-14 -load=build/lib/LLVMSymphonyPlus.so -march=symphonyplus -filetype=asm input.ll -o output.asm
```

## Current Status

- [x] Basic target infrastructure
- [x] Register definitions (GPR, reserved registers)
- [x] MC layer (assembler backend, code emitter, instruction printer)
- [ ] Instruction set encoding (TableGen)
- [ ] Instruction selection (ISel)
- [ ] Register allocation
- [ ] Code generation passes
- [ ] Calling conventions
- [ ] Instruction scheduling

## Notes

- Built as OOT (out-of-tree) plugin - loads with `llc-14 -load`
- ELF object writer is deferred; using assembly output (`llc -filetype=asm`) for now
- CSR registers are accessed via csrr/csrw instructions with immediate indices, not as TableGen registers
- Only R1-R13 are allocatable by the register allocator; ZR, SP, and FLAGS are reserved
