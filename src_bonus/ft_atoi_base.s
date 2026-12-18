section .text
	global ft_atoi_base
	extern ft_strlen
	extern _is_duplicate
	extern _is_white_space

;===========================================================;
; int _is_duplicate(char c, char *str)					   	;
;===========================================================;
_is_duplicate:
.loop:
	lodsb ; al = *rsi, rsi++
	test al, al
	jz .false
	cmp al, dil
	je .true
	jmp .loop
.true:
	mov eax, 1
	ret
.false:
	mov eax, 0
	ret


;===========================================================;
; int _is_white_space(char c)								;
;===========================================================;
_is_white_space:
	cmp dil, ' '
	je .true
	cmp dil, 9
	jb .false
	cmp dil, 13
	jbe .true
	jmp .false
.true:
	mov rax, 1
	ret
.false:
	mov rax, 0
	ret


;===========================================================;
; int _check_base(char *str)					   			;
;===========================================================;
; _base_is_correct:
; .loop:
; 	mov rsi, rdi
; 	lodsb
; 	mov dil, al
	











































; _check_base:
; 	test rdi, rdi
; 	jz .error
; 	cmp byte[rdi], 0
; 	je .error
; 	cmp byte[rdi + 1], 0
; 	jz .error
; 	mov r8, rdi
; .next:
; 	push rdi
; 	movzx edi, byte[r8]
; 	call _check_char
; 	pop rdi
; 	cmp rax, 0
; 	jl .error
; 	mov rax, 0
; 	mov r9b, byte[r8]
; 	test r9b, r9b
; 	jz .end
; 	inc r8
; .loop:
; 	cmp byte[r8 + rax], 0
; 	je .next
; 	cmp byte[r8 + rax], r9b
; 	je .error
; 	inc rax
; 	jmp .loop
; .error:
; 	mov rax, -1
; 	ret
; .end:
; 	mov rax, 0
; 	ret


; _check_char:
; 	cmp rdi, '+'
; 	je .error
; 	cmp rdi, '-'
; 	je .error
; 	cmp rdi, ' '
; 	je .error
; 	cmp rdi, 9
; 	jl .ok
; 	cmp rdi, 13
; 	jl .error
; 	jmp .ok
; .error:
; 	mov rax, -1
; 	ret
; .ok:
; 	mov rax, 0
; 	ret

; _get_value:
; 	mov rax, 0
; .loop:
; 	cmp byte[rsi + rax], 0
; 	je .error
; 	cmp dil, byte[rsi + rax]
; 	je .end
; 	inc rax
; 	jmp .loop
; .error:
; 	mov rax, -1
; .end:
; 	ret


; ft_atoi_base:
; 	mov rdx, rdi
; 	mov rdi, rsi
; 	call _check_base
; 	cmp rax, 0
; 	jl .error
; 	call ft_strlen
; 	cmp rax, 2
; 	jl .error
; 	mov rcx, rax
; .init:
; 	mov r9, rdx
; 	mov rsi, rdi
; 	mov r8, 0
; .loop:
; 	mov rax, r8
; 	mul rcx
; 	mov r8, rax
; 	mov dil, byte[r9]
; 	call _get_value
; 	add r8, rax
; 	inc r9
; 	cmp [r9], 0
; 	je .end
; 	jmp .loop
; .error:
; 	mov rax, -1
; 	ret
; .end:
; 	mov rax, r8
; 	ret


