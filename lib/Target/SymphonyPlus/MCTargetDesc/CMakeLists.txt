add_llvm_library(LLVMSymphonyPlusDesc
  SymphonyPlusMCTargetDesc.cpp
  SymphonyPlusAsmBackend.cpp
  SymphonyPlusELFObjectWriter.cpp
  SymphonyPlusInstPrinter.cpp
  SymphonyPlusMCAsmInfo.cpp
  SymphonyPlusMCCodeEmitter.cpp
  )

add_dependencies(LLVMSymphonyPlusDesc
  LLVMSymphonyPlusInfo
  )
