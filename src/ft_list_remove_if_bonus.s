section .text
	global ft_list_remov_if
	extern free
;t_list **begin_list, 
;void *data_ref, 
;int (*cmp)(), 
;void (*free_fct)(void *)

struc t_list
    .data: resq 1
    .next: resq 1
endstruc

ft_list_remov_if:
	push r12 ;act node
	push r13 ;data ref
	push r14 ;cmp funct
	push r15 ;free func
	push rbx ;head

.error:
.end:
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