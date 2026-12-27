add_llvm_library(LLVMSymphonyPlusDesc
  SymphonyPlusMCTargetDesc.cpp
  SymphonyPlusAsmBackend.cpp
  SymphonyPlusInstPrinter.cpp
  SymphonyPlusMCAsmInfo.cpp
  SymphonyPlusMCCodeEmitter.cpp
  )

add_dependencies(LLVMSymphonyPlusDesc
  LLVMSymphonyPlusInfo
  )
