section .text
	global ft_list_push_front
	extern malloc

struc t_list
    .data: resq 1
    .next: resq 1
endstruc

;===========================================================;
; void ft_list_push_front(t_list **begin_list, void *data)	;
;===========================================================;
ft_list_push_front:
	push rdi
	push [rdi]
	push rsi
	mov rdi, t_list_size
	call malloc
	test rax, rax
	jz .error
	pop rsi
	pop rdx
	mov [rax + t_list.data], rsi
	mov [rax + t_list.next], rdx
	pop rdi
	mov [rdi], rax
	ret
.error:
	ret
