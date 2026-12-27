; RUN: %llc -load=%sympl_plugin -march=symphonyplus -filetype=null -print-after=finalize-isel %s 2>&1 | %FileCheck %s

; 硬件没有 sext 指令，ISel 手动展开为 lsl+asr 对
define i32 @sext8(i8 %a) {
  %c = sext i8 %a to i32
  ret i32 %c
}

; CHECK-LABEL: function sext8:
; CHECK: LSLri {{.*}}, 24
; CHECK: ASRri {{.*}}, 24
; CHECK: $r1 = COPY
; CHECK: RETI

define i32 @sext16(i16 %a) {
  %c = sext i16 %a to i32
  ret i32 %c
}

; CHECK-LABEL: function sext16:
; CHECK: LSLri {{.*}}, 16
; CHECK: ASRri {{.*}}, 16
; CHECK: $r1 = COPY
; CHECK: RETI
