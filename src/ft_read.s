section .text
	global ft_read
	extern __errno_location

ft_read:
	xor eax, eax	; set rax to 0 for the read syscall
	syscall			; execute the read syscall
	test rax, rax		; compare the return value with 0
	js .error		; jump to .error if the return value is negative
	ret				; return to the caller
.error:
	neg eax			; convert the negative error code to a positive value
	push rax		; save the error code on the stack
	call __errno_location wrt ..plt ; get the address of errno
	pop rdx			; retrieve the saved error code
	mov [rax], edx	; store the error code in errno
	mov rax, -1		; set the return value to -1
.end:
	ret				; return to the caller