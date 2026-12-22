section .text
	global ft_strcpy

;===========================================================;
; char *ft_strcpy(char *dest, const char *src)				;
;===========================================================;
ft_strcpy:
	mov rax, rdi	; save the address of destination string in return register
.loop:
	mov dl, [rsi] 	; move the first byte of string 1 in dl (rdx 8 lowest bits register)
	mov [rdi], dl 	; move the byte into string 2
	inc rsi			; go to next char in string 1
	inc rdi			; go to next char in string 2
	test dl, dl		; check if char is \0
	jnz .loop		; if not 0 go to .loop
	ret				; return to the caller
