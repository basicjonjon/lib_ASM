/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libasm.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jle-doua <jle-doua@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 18:10:10 by jle-doua          #+#    #+#             */
/*   Updated: 2026/12/03 19:07:57 by jle-doua         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/types.h>

typedef struct s_list
{
	void *data;
	struct s_list *next;
} t_list;

size_t ft_strlen(const char *str);
char *ft_strcpy(char *dest, const char *src);
int ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t nbyte);
ssize_t ft_read(int fd, void *buf, size_t count);
char *ft_strdup(const char *s);
int ft_atoi_base(char *str, char *base);
void ft_list_push_front(t_list **begin_list, char *data);
unsigned int ft_list_size(t_list *begin_list);

int ft_list_sort(t_list **begin_list, int (*cmp)());

int _is_sort(t_list *list, int (*cmp)(const char *, const char *));

// int _check_list(t_list *list, int (*cmp)(const char *, const char *));


// char *ft_list_get_data(t_list **begin_list);
// t_list *ft_list_get_next(t_list **begin_list);




