section .text
	global ft_write
	extern __errno_location

;===========================================================;
; ssize_t ft_write(int fd, const void *buf, size_t nbyte)	;
;===========================================================;
ft_write:
    mov eax, 1          ; set the write syscall number
    syscall             ; execute the syscall
    test rax, rax       ; check the sign of the return value
    js .error           ; jump if the return value is negative
    ret
.error:
    neg eax             ; convert the error code to a positive value
    push rax            ; save the error code and align the stack
    call __errno_location wrt ..plt ; get errno address
    pop rdx             ; restore the error code
    mov [rax], edx      ; store the error code in errno
    mov rax, -1         ; return -1
    ret

