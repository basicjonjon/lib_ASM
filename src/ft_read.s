section .text
	global ft_read
	extern __errno_location

;===========================================================;
; ssize_t ft_read(int fd, void *buf, size_t count)			;
;===========================================================;
ft_read:
	xor eax, eax	; set rax to 0 for the read syscall
	syscall			; call read
	test rax, rax	; compare the return value with 0
	js .error		; jump to .error if the return value is negative
	ret				; return to the caller
.error:
	neg eax			; convert the negative error code to a positive value
	push rax		; save the error code on the stack
	call __errno_location wrt ..plt ; get the address of errno
	pop rdx			; restore the saved error code
	mov [rax], edx	; store the error code in errno
	mov rax, -1		; set the return value to -1
	ret				; return to the caller
