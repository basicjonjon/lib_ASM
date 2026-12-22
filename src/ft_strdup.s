section .text
	global ft_strdup
	extern ft_strlen
	extern malloc

;===========================================================;
; char *ft_strdup(const char *s)							;
;===========================================================;
ft_strdup:
	push rdi		; save string in stack
.get_length:
	call ft_strlen	; get length of string
.malloc:
	mov rdi, rax	; mov strlen result in rdi
	call malloc wrt ..plt ; call malloc
	pop rdi			; recover string in stack
	test rax, rax	; check if the Malloc worked
	jz .error		; if 0 got to .error
	push rax		; save adresse of malloc in stack
.loop:
	mov dl, [rdi]	; move the first byte of string 1 in dl (rdx 8 lowest bits register)
	mov [rax], dl	; move dl in fisrt byte of destination
	test dl, dl		; test if char is \0
	jz .end			; if 0 got to .end
	inc rdi			; go to next char in string 1
	inc rax			; go to next char in dest string
	jmp .loop		; jump to .loop
.error:
	mov rax, 0		; if error, return null
	ret				; return to the caller
.end:
	pop rax			; recover adresse of destination
	ret				; return to the caller
