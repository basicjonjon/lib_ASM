section .text
	global ft_list_size

struc t_list
    .data: resq 1
    .next: resq 1
endstruc

;===========================================================;
; unsigned int ft_list_size(t_list *begin_list)				;
;===========================================================;
ft_list_size:
	mov rdx, rdi
	mov rax, 0
.loop:
	test rdx, rdx
	jz .end
	mov rdx, [rdx + t_list.next]
	inc rax
	jmp .loop
.end:
	ret