# OOT plugin build - build as shared library
add_llvm_library(LLVMSymPl SHARED
  SymPlTargetInfo.cpp
  SymPlTargetMachine.cpp
  SymPlRegisterInfo.cpp
  )

add_subdirectory(MCTargetDesc)
