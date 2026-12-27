; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; 直接调用：实参拷入 r1..，CALLI 携带隐式返回寄存器，结果从 r1 读回
define i32 @callee(i32 %x) {
  ret i32 %x
}

; CHECK-LABEL: function callee:
; CHECK: RETI

define i32 @caller(i32 %a) {
  %r = call i32 @callee(i32 %a)
  ret i32 %r
}

; CHECK-LABEL: function caller:
; CHECK: $r1 = COPY
; CHECK: CALLI @callee, implicit $r1
; CHECK: $r1 = COPY
; CHECK: RETI
