section .text
	global ft_list_sort
	global _check_list
	global _is_sort

struc t_list
    .data: resq 1
    .next: resq 1
endstruc

_is_sort:
	;pas besoin d'aligner la stack car 3 push + 24 octets + 8 si eventuellement un call, donc 32 % 16= 0, stack aligne
	push r12; actual num
	push r13; second num
	push r14; function cmp
	mov r12, rdi;
	test r12, r12
	jz .error
	mov r13, [rdi + t_list.next]
	mov r14, rsi
.check_end:
	test r13, r13
	jz .ok
.loop:
	mov rdi, [r12 + t_list.data]
	mov rsi, [r13 + t_list.data]
	call r14
	cmp eax, 0
	jg .error
	mov r12, r13
	mov r13, [r12 + t_list.next]
	jmp .check_end
.ok:
	mov eax, 1
	jmp .end
.error:
	mov eax, -1
.end:
	pop r14
	pop r13
	pop r12
	ret

ft_list_sort:
	; need stack alignement vefore call, finalement plus besoin de l'alignement
	push r12; n1
	push r13; n2
	push r14; function
	push r15; head
	push rbx; switch
	mov r15, [rdi]
	test r15, r15
	jz .error
	mov r12, r15
	mov r13, [r12 + t_list.next]
	test r13, r13
	jz .error
	mov r14, rsi
.sort_test:
	mov rdi, r15
	mov rsi, r14
	; sub rsp, 8; alignement de la stack sur 16 octets
	call _is_sort
	; add rsp, 8; desalignement de la stack sur 16 octets
	; jmp .end
	cmp eax, 0
	jg .ok
.next:
	mov r12, r15
	mov r13, [r12 + t_list.next]
.loop:
.test_n1_n2:
	mov rdi, [r12 + t_list.data]
	mov rsi, [r13 + t_list.data]
	call r14
	cmp eax, 0
	jle .mov_in_list
.switch:
	mov rbx, [r12 + t_list.data]; n1
	mov rdx, [r13 + t_list.data]; n2
	mov [r12 + t_list.data], rdx
	mov [r13 + t_list.data], rbx
.mov_in_list:
	mov r12, r13
	mov r13, [r12 + t_list.next]
	test r13, r13
	jz .sort_test
	jmp .loop
.ok:
	mov eax, 1
	jmp .end
.error:
	mov eax, -1
.end:
	pop rbx 
	pop r15
	pop r14
	pop r13
	pop r12
	ret



; _check_list:
; 	push r12 ;node 1 = 2
; 	push r13 ;node 2 = 3
; 	push r14 ;cmp
; 	mov r14, rsi
; 	mov r12, rdi
; 	test r12, r12
; 	jz .ok
; 	mov r13, [rdi + t_list.next]
; 	test r13, r13
; 	jz .ok
; .loop:
; 	mov rdi, [r12 + t_list.data]
; 	mov rsi, [r13 + t_list.data]
; 	call r14
; 	cmp eax, 0
; 	jg .error
; 	mov r12, r13
; 	mov r13, [r12 + t_list.next]
; 	test r13, r13
; 	jz .ok
; 	jmp .loop
; .error:
; 	mov rax, -1
; 	jmp .end
; .ok:
; 	mov rax, 0
; .end:
; 	pop r14
; 	pop r13
; 	pop r12
; 	ret



; ft_list_sort:
; 	push rbx ; head
; 	push r12 ; fonction cmp
; 	push r13 ; node a
; 	push r14 ; node b
; 	push r15 ; switch
; 	mov rbx, rdi
; 	mov r12, rsi
; 	; jmp .loop
; .check:
; 	mov rdi, [rbx]
; 	mov rsi, r12
; 	call _check_list
; 	cmp rax, 0
; 	jz .end
; 	jmp .loop
; .switch:
; 	mov r15, [r13 + t_list.data]
; 	mov rdx, [r14 + t_list.data]
; 	mov [r13 + t_list.data], rdx
; 	mov [r14 + t_list.data], r15
; 	jmp .after_switch
; .next:
; 	mov r13, [rbx]
; 	mov r14, [r13 + t_list.next]
; .loop:
; 	mov rdi, r13
; 	mov rdi, r14
; 	call r12
; 	cmp rax, 0
; 	jl .switch
; .after_switch:
; 	mov r13, r14
; 	mov r14, [r13 + t_list.next]
; 	test r14, r14
; 	jz .check
; 	jmp .next
; .end:
; 	pop r15
; 	pop r14
; 	pop r13
; 	pop r12
; 	pop rbx
; 	ret