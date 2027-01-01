; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

%Pair = type { i32, i32 }

define i32 @get_pair(%Pair %p) {
entry:
  %x = extractvalue %Pair %p, 0
  %y = extractvalue %Pair %p, 1
  %z = add i32 %x, %y
  ret i32 %z
}

; CHECK-LABEL: function get_pair:
; CHECK: Function Live Ins: $r1 in %0, $r2 in %1
; CHECK-DAG: COPY $r1
; CHECK-DAG: COPY $r2
; CHECK: ADDrr
; CHECK: $r1 = COPY
; CHECK: RETI

%Five = type { i32, i32, i32, i32, i32 }

define i32 @get_five(%Five %p) {
entry:
  %v1 = extractvalue %Five %p, 0
  %v2 = extractvalue %Five %p, 1
  %v3 = extractvalue %Five %p, 2
  %v4 = extractvalue %Five %p, 3
  %v5 = extractvalue %Five %p, 4
  %s1 = add i32 %v1, %v2
  %s2 = add i32 %s1, %v3
  %s3 = add i32 %s2, %v4
  %s4 = add i32 %s3, %v5
  ret i32 %s4
}

; CHECK-LABEL: function get_five:
; CHECK: Function Live Ins: $r1 in %0, $r2 in %1, $r3 in %2, $r4 in %3
; CHECK: ADDri $sp, 4
; CHECK: LOAD32_R
; CHECK: $r1 = COPY
; CHECK: RETI
