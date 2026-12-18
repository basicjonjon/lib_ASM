section .text
	global ft_list_remove_if
	extern free

struc t_list
    .data: resq 1
    .next: resq 1
endstruc

ft_list_remove_if:
	push r12
	push r13
	push r14
	push r15
	push rbx
	push rbp
.init:
	mov r12, [rdi]
	mov r13, rsi
	mov r14, rdx
	mov r15, rcx
	mov rbx, rdi
.first_node_check:
	mov rdi, [r12 + t_list.data]
	mov rsi, r13
	sub rsp, 8
	call r14
	add rsp, 8
	test rax, rax
	jnz .next
.del_first_node:
	mov rdi, [r12 + t_list.next]
	mov [rbx], rdi 
	mov rdi, [r12 + t_list.data]
	sub rsp, 8
	call r15
	add rsp, 8
	mov rdi, r12
	sub rsp, 8
	call free
	add rsp, 8
	mov r12, [rbx]
	jmp .first_node_check
.loop:
.next:
	mov r11, r12
	mov r12, [r12 + t_list.next]
	test r12, r12
	jz .end
.check_node:
	mov rdi, [r12 + t_list.data]
	mov rsi, r13
	sub rsp, 8
	add rsp, 8
	call r14
	sub rsp, 8
	add rsp, 8
	test rax, rax
	jnz .next
.del_node:
	mov rbp, [r12 + t_list.next]
	mov [r11 + t_list.next], rbp
	mov rdi, [r12 + t_list.data]
	sub rsp, 8
	add rsp, 8
	call r15
	sub rsp, 8
	add rsp, 8
	mov rdi, r12
	sub rsp, 8
	add rsp, 8
	call free
	sub rsp, 8
	add rsp, 8
	mov r12, rbp
	test r12, r12
	jz .end
	jmp .check_node
.end:
	pop rbp
	pop rbx
	pop r15
	pop r14
	pop r13
	pop r12
	ret











; ft_list_remov_if:
; 	push r12 ;act node
; 	push r13 ;data ref
; 	push r14 ;cmp funct
; 	push r15 ;free func
; 	push rbx ;head
; .init:
; 	mov rbx, [rdi]
; 	mov r12, [rdi]
; 	mov r13, rsi
; 	mov r14, rdx
; 	mov r15, r10
; .check:
; 	test rbx, rbx
; 	jz .error
; .check_first_node:
; 	mov rdi, [r12 + t_list.data]
; 	mov rsi, r13
; 	call r14
; 	cmp rax, 1
; 	jne .cmp_node
; .del_first_node:
; 	mov rdi, r12
; 	mov rbx, [r12 + t_list.next]
; 	call r15
; 	mov r12, rbx
; 	jmp .check_first_node
; .loop:
; .del_node:
; 	mov rdi, [r12 + t_list.next] ; node a suprimer
; 	mov rsi, [rdi + t_list.next] ; rsi = new next nodes
; 	mov [r12 + t_list.next], rsi ; r12.next = new next nodes
; 	call r15; call free
; .next_node:
; 	mov r12, [r12 + t_list.next] ; next
; 	test r12, r12
; 	jz .end
; .cmp_node:
; 	mov rdi, [r12 + t_list.next]; nodes +1 
; 	mov rdi, [rdi + t_list.data]; data nodes +1 
; 	mov rsi, r13; data comp
; 	call r14
; 	cmp rax, 1
; 	jne .del_node
; 	jmp .next_node
; .error:
; .end:
; 	pop rbx
; 	pop r15
; 	pop r14
; 	pop r13
; 	pop r12
; 	ret