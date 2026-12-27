# OOT plugin build - build as shared library
add_llvm_library(LLVMSymphonyPlus SHARED
  SymphonyPlusTargetInfo.cpp
  SymphonyPlusTargetMachine.cpp
  SymphonyPlusRegisterInfo.cpp
  )

add_subdirectory(MCTargetDesc)
