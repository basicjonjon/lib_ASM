section .text
	global ft_strcmp

;===========================================================;
; int ft_strcmp(const char *s1, const char *s2)				;
;===========================================================;
ft_strcmp:
.loop:
	movzx eax, byte[rdi]	; load one byte from the first string and zero-extend it
	movzx edx, byte[rsi]	; load one byte from the second string and zero-extend it
	sub eax, edx			; check if the character is null
	jnz .end				; jump to .end if the null terminator is reached
    test edx, edx			; check if char is '\0'
    jz .end					; jump to .end if char is '\0'
	inc rdi					; advance the first string pointer
	inc rsi					; advance the second string pointer
	jmp .loop				; repeat the loop
.end:
	ret						; return to the caller
