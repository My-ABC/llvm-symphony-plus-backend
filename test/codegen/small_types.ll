; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; i8/i16 按 32 位槽位传参与返回（占 r1/r2，与 i32 相同）
define i8 @re8(i8 %a) {
  ret i8 %a
}

; CHECK-LABEL: function re8:
; CHECK: Function Live Ins: $r1 in %0
; CHECK: $r1 = COPY
; CHECK: RETI

define i16 @re16(i16 %a) {
  ret i16 %a
}

; CHECK-LABEL: function re16:
; CHECK: Function Live Ins: $r1 in %0
; CHECK: $r1 = COPY
; CHECK: RETI

; i8 运算直接使用 32 位寄存器指令，低 8 位有效
define i8 @arg8(i8 %a, i8 %b) {
  %c = add i8 %a, %b
  ret i8 %c
}

; CHECK-LABEL: function arg8:
; CHECK: Function Live Ins: $r1 in %0, $r2 in %1
; CHECK-DAG: COPY $r1
; CHECK-DAG: COPY $r2
; CHECK: ADDrr
; CHECK: $r1 = COPY
; CHECK: RETI

; zext i8 -> i32 由 legalizer 展开为 ANDri 255
define i32 @ext(i8 %a) {
  %c = zext i8 %a to i32
  ret i32 %c
}

; CHECK-LABEL: function ext:
; CHECK: ANDri
; CHECK: $r1 = COPY
; CHECK: RETI
