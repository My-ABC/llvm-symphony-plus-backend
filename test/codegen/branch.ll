; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; 无条件分支（当前 ISel 仅支持无条件跳转）
define i32 @br(i32 %a) {
entry:
  br label %next

next:
  ret i32 %a
}

; CHECK-LABEL: function br:
; CHECK: RETI
