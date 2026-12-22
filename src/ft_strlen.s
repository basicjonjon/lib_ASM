section .text
	global ft_strlen

;===========================================================;
; size_t ft_strlen(const char *str)							;
;===========================================================;
ft_strlen:
	xor eax, eax 			; set rax to 0 for counter
	jmp .check				; go to .check
.loop:
	inc rax 				; increment counter
.check:
	cmp byte [rdi + rax], 0 ; compare the char value with 0
	jne .loop 				; jmp to .loop if char is '\0''
	ret 					; return to the caller
