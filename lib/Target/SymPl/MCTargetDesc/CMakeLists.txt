# OOT plugin build - build as shared library
add_llvm_library(LLVMSymPlDesc SHARED
  SymPlMCTargetDesc.cpp
  SymPlAsmBackend.cpp
  SymPlInstPrinter.cpp
  SymPlMCAsmInfo.cpp
  SymPlMCCodeEmitter.cpp
  )

add_dependencies(LLVMSymPlDesc
  LLVMSymPl
  )

target_link_libraries(LLVMSymPlDesc PRIVATE LLVMSymPl)
