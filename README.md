# LLVM Symphony Plus Backend

LLVM backend for Symphony Plus v1.1 CPU architecture.

## Architecture Overview

Symphony Plus is a 32-bit RISC-style CPU with:
- 16 general-purpose registers (r1-r12, sp, flags, zr)
- 2 CSR registers (iflags, iarg0)
- 32-bit fixed-length instructions
- Memory: 64MiB main, 16MiB external, 16MiB non-volatile
- Interrupt/exception support with timer interrupt

## Project Structure

```
lib/Target/SymphonyPlus/
├── CMakeLists.txt                    # Main CMake configuration
├── SymphonyPlus.td                   # Target description (TableGen)
├── SymphonyPlusTargetInfo.h/cpp       # Target registration
├── SymphonyPlusTargetMachine.h/cpp   # Target machine and pass config
└── MCTargetDesc/
    ├── CMakeLists.txt                # MC layer CMake
    ├── SymphonyPlusMCTargetDesc.h/cpp # MC target description
    ├── SymphonyPlusMCAsmInfo.h/cpp    # Assembly info
    ├── SymphonyPlusInstPrinter.h/cpp # Instruction printer
    ├── SymphonyPlusAsmBackend.h/cpp   # Assembler backend
    ├── SymphonyPlusMCCodeEmitter.h/cpp # Code emitter
    └── SymphonyPlusELFObjectWriter.h/cpp # ELF object writer
```

## Next Steps

1. Define registers in TableGen (.td files)
2. Define instruction set encoding
3. Implement instruction selection (ISel)
4. Implement register allocation
5. Implement code generation passes
6. Add support for calling conventions
7. Implement instruction scheduling
