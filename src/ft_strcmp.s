section .text
	global ft_strcmp

ft_strcmp:
.loop:
	movzx eax, byte[rdi]	; load one byte from the first string and zero-extend it
	movzx edx, byte[rsi]	; load one byte from the second string and zero-extend it
	cmp eax, edx			; compare the two characters
	jne .diff				; jump to .diff if the characters differ
	sub eax, eax			; check if the character is null
	jz .end					; jump to .end if the null terminator is reached
	inc rdi					; advance the first string pointer
	inc rsi					; advance the second string pointer
	jmp .loop				; repeat the loop
.end:
	ret						; return to the caller