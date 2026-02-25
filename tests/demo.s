; tests/demo.s
; Basit bir ARM64 programı
.global _main
.align 2

_main:
    mov x0, #1       ; stdout
    adr x1, msg      ; mesaj adresi
    mov x2, #13      ; mesaj uzunluğu
    mov x16, #4      ; write syscall (macOS)
    svc #0           ; syscall yap

    mov x0, #0       ; exit code 0
    mov x16, #1      ; exit syscall
    svc #0

msg: .ascii "Hello ARM64!\n"