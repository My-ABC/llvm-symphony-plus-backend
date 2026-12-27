; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; i32 参数依次进入 r1, r2；返回值写回 r1
define i32 @add(i32 %a, i32 %b) {
  %c = add i32 %a, %b
  ret i32 %c
}

; CHECK-LABEL: function add:
; CHECK: Function Live Ins: $r1 in %0, $r2 in %1
; CHECK-DAG: COPY $r1
; CHECK-DAG: COPY $r2
; CHECK: ADDrr
; CHECK: $r1 = COPY
; CHECK: RETI
