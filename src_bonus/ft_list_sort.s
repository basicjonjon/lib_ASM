section .text
	global ft_list_sort

struc t_list
    .data: resq 1
    .next: resq 1
endstruc

;===========================================================;
; int ft_list_sort(t_list **begin_list, int (*cmp)())		;
;===========================================================;
_is_sort:
	push r12
	push r13
	push r14
	mov r12, rdi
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
	push r12
	push r13
	push r14
	push r15
	push rbx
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
	call _is_sort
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

