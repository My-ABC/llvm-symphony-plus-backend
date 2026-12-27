; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; 寄存器型 ALU：sub / mul / xor
define i32 @ops(i32 %a, i32 %b) {
  %s = sub i32 %a, %b
  %m = mul i32 %s, 7
  %x = xor i32 %m, %b
  ret i32 %x
}

; CHECK-LABEL: function ops:
; CHECK-DAG: COPY $r1
; CHECK-DAG: COPY $r2
; CHECK: SUBrr
; CHECK: MULLri
; CHECK: XORrr
; CHECK: $r1 = COPY
; CHECK: RETI

; 立即数型 ALU：add 42
define i32 @imm(i32 %a) {
  %c = add i32 %a, 42
  ret i32 %c
}

; CHECK-LABEL: function imm:
; CHECK: ADDri
; CHECK: $r1 = COPY
; CHECK: RETI
