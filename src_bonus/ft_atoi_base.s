section .text
	global ft_atoi_base
	extern ft_strlen

;===========================================================;
; int _is_duplicate(char c, char *str)					   	;
;===========================================================;
_is_duplicate:
.loop:
	lodsb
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
_is_unauthorized_char:
	cmp dil, '-'
	je .true
	cmp dil, '+'
	je .true
	cmp dil, ' '
	je .true
	cmp dil, 9
	jb .false
	cmp dil, 13
	jbe .true
.false:
	mov eax, 0
	ret
.true:
	mov eax, 1
	ret

;===========================================================;
; int _base_is_correct(char *str)							;
;===========================================================;
_base_is_correct:
	push r12 ; for save str
	mov r12, rdi
.check_length:
	cmp [r12], 0
	je .false
	cmp [r12 + 1], 0
	je .false
.check_rules:
.loop:
	cmp [r12], 0
	jz .true
.check_whitespace:
	mov dil, byte [r12] 	
	call _is_unauthorized_char
	test eax, eax
	jnz .false
.check_duplicate:
	mov dil, byte [r12] 	
	lea rsi, [r12 + 1] 		
	call _is_duplicate
	test eax, eax
	jnz .false
.next:
	inc r12
	jmp .loop
.true:
	mov eax, 1
	jmp .end
.false:
	mov eax, 0
.end:
	pop r12
	ret

;===========================================================;
; void _skip_whitespace(char *str)							;
;===========================================================;
_skip_whitespace:
.loop:
	cmp [rdi], ' '
	je .next
	cmp [rdi], 9
	jb .end
	cmp [rdi], 13
	ja .end
.next:
	inc rdi
	jmp .loop
.end:
	ret

;===========================================================;
; int _count_sign(char *str)								;
;===========================================================;

_count_sign:
	xor rax, rax
	xor rdx, rdx
	mov rbx, 2
.loop:
	cmp [rdi], '+'
	je .next
	cmp [rdi], '-'
	je .inc
.end:
	div rbx
	mov rax, rdx
	ret
.inc:
	inc rax
.next:
	inc rdi
	jmp .loop

;===========================================================;
; void _skip_sign(char *str)								;
;===========================================================;
_skip_sign:
.loop:
	cmp [rdi], '+'
	je .next
	cmp [rdi], '-'
	je .next
.end:
	ret
.next:
	inc rdi
	jmp .loop

;===========================================================;
; int _find_index(char c, char *str)						;
;===========================================================;
_find_index:
	push rbx
	xor rbx, rbx
.loop:
	lodsb
	test al, al
	jz .error
	cmp al, dil
	je .ok
	inc rbx
	jmp .loop
.error:
	mov rax, -1
	jmp .end
.ok:
	mov rax, rbx
.end:
	pop rbx
	ret

;===========================================================;
; int ft_atoi_base(char *str, char *base)					;
;===========================================================;
ft_atoi_base:
	push r12 ; str
	push r13 ; base
	push r14 ; res
	push r15 ; str clean
	mov r12, rdi
	mov r13, rsi
	mov r14, 0
.check:
	mov rdi, r13
	call _base_is_correct
	test eax, eax
	jz .end
.get_baselen:
	mov rdi, r13
	call ft_strlen
	mov rcx, rax
.skip_char:
	mov rdi, r12
	call _skip_whitespace
	mov r12, rdi
	call _skip_sign
	mov r15, rdi
.loop:
	mov rsi, r15
	lodsb
	test al, al
	jz .neg
	mov r15, rsi
.convert:
	mov dil, al
	mov rsi, r13
	call _find_index
	cmp rax, -1
	je .neg
	push rax
	mov rax, r14
	mul rcx
	mov r14, rax
	pop rax
	add r14, rax
	jmp .loop
.neg:
	mov rdi, r12
	call _count_sign
	test rax, rax
	jz .end
	neg r14
.end:
	mov rax, r14
	pop r15
	pop r14
	pop r13
	pop r12
	ret
