# OOT plugin build - build as shared library
add_llvm_library(LLVMSymphonyPlusDesc SHARED
  SymphonyPlusMCTargetDesc.cpp
  SymphonyPlusAsmBackend.cpp
  SymphonyPlusInstPrinter.cpp
  SymphonyPlusMCAsmInfo.cpp
  SymphonyPlusMCCodeEmitter.cpp
  )

add_dependencies(LLVMSymphonyPlusDesc
  LLVMSymphonyPlus
  )

target_link_libraries(LLVMSymphonyPlusDesc PRIVATE LLVMSymphonyPlus)
