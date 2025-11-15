[BITS 64]      ; We are targeting 64-bit Windows
DEFAULT REL    ; Use RIP-relative addressing by default

EXTERN entry   ; The C++ entry function we will call

GLOBAL shellcode_start

SECTION .text$A  ; This is the very first section in our binary

; The absolute start of the shellcode.
shellcode_start:
    ; Standard function prologue to create a shadow space and align the stack
    push    rsi
    mov     rsi, rsp
    and     rsp, 0FFFFFFFFFFFFFFF0h
    sub     rsp, 020h
    
    ; Call our main C++ logic
    call    entry
    
    ; Restore the stack and return
    mov     rsp, rsi
    pop     rsi
    ret
