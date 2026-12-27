# OOT plugin build - build as shared library

#===----------------------------------------------------------------------===//
# TableGen：使用系统安装的 llvm-tblgen 生成 .inc 文件
#===----------------------------------------------------------------------===//
set(SYMPL_TBLGEN llvm-tblgen-14)
set(SYMPL_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/gen)
file(MAKE_DIRECTORY ${SYMPL_GEN_DIR})

set(SYMPL_TBLGEN_INCLUDES)
foreach(inc ${LLVM_INCLUDE_DIRS})
  list(APPEND SYMPL_TBLGEN_INCLUDES -I${inc})
endforeach()

set(SYMPL_TD_DEPS
  ${CMAKE_CURRENT_SOURCE_DIR}/SymPl.td
  ${CMAKE_CURRENT_SOURCE_DIR}/SymPlRegisterInfo.td
  ${CMAKE_CURRENT_SOURCE_DIR}/SymPlInstrInfo.td
  )

foreach(spec "register-info:RegisterInfo" "instr-info:InstrInfo" "subtarget:SubtargetInfo" "dag-isel:DAGISel")
  string(REPLACE ":" ";" spec_parts ${spec})
  list(GET spec_parts 0 gen_name)
  list(GET spec_parts 1 out_name)
  set(out_file ${SYMPL_GEN_DIR}/SymPlGen${out_name}.inc)
  add_custom_command(
    OUTPUT ${out_file}
    COMMAND ${SYMPL_TBLGEN}
      ${SYMPL_TBLGEN_INCLUDES}
      -I${CMAKE_CURRENT_SOURCE_DIR}
      -gen-${gen_name}
      -o ${out_file}
      ${CMAKE_CURRENT_SOURCE_DIR}/SymPl.td
    DEPENDS ${SYMPL_TD_DEPS}
    COMMENT "TableGen SymPlGen${out_name}.inc"
    VERBATIM
    )
  list(APPEND SYMPL_GEN_FILES ${out_file})
endforeach()

add_custom_target(SymPlTableGen DEPENDS ${SYMPL_GEN_FILES})

include_directories(${SYMPL_GEN_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

add_llvm_library(LLVMSymPl SHARED
  SymPlTargetInfo.cpp
  SymPlTargetMachine.cpp
  SymPlRegisterInfo.cpp
  SymPlFrameLowering.cpp
  SymPlSubtarget.cpp
  SymPlInstrInfo.cpp
  SymPlTargetLowering.cpp
  SymPlISelDAGToDAG.cpp
  SymPlAsmPrinter.cpp
  MCTargetDesc/SymPlMCTargetDesc.cpp
  MCTargetDesc/SymPlAsmBackend.cpp
  MCTargetDesc/SymPlInstPrinter.cpp
  MCTargetDesc/SymPlMCAsmInfo.cpp
  MCTargetDesc/SymPlMCCodeEmitter.cpp
  )

add_dependencies(LLVMSymPl SymPlTableGen)
