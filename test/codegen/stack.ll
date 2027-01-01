; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

define i32 @stack_slot(i32 %x) {
entry:
  %slot = alloca i32, align 4
  store volatile i32 %x, i32* %slot, align 4
  %value = load volatile i32, i32* %slot, align 4
  %sum = add i32 %value, 1
  ret i32 %sum
}

; CHECK-LABEL: function stack_slot:
; CHECK: ADDri $sp, -4
; CHECK: STORE32_R
; CHECK: LOAD32_R
; CHECK: RETI
