; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; i64 参数占 r1(高32)+r2(低32)，返回值同样占 r1+r2
define i64 @id(i64 %a) {
  ret i64 %a
}

; CHECK-LABEL: function id:
; CHECK: Function Live Ins: $r1 in %0, $r2 in %1
; CHECK: liveins: $r1, $r2
; CHECK: $r1 = COPY
; CHECK: $r2 = COPY
; CHECK: RETI
