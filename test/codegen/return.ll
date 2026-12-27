; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; 返回常量：i32 0 -> MOVRI + COPY 到 r1
define i32 @ret_const() {
  ret i32 0
}

; CHECK-LABEL: function ret_const:
; CHECK: MOVRI 0
; CHECK: $r1 = COPY
; CHECK: RETI

; 返回参数：原样从 r1 读回再写 r1
define i32 @ret_arg(i32 %a) {
  ret i32 %a
}

; CHECK-LABEL: function ret_arg:
; CHECK: Function Live Ins: $r1 in %0
; CHECK: $r1 = COPY
; CHECK: RETI
