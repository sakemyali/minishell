/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 08:41:09 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (f == NULL)
		return ;
	while (lst != NULL)
	{
		(*f)(lst -> content);
		lst = lst -> next;
	}
}

// #include <stdio.h>

// void to_upper(void *content);
// void print_list(t_list *lst);

// int main(void)
// {
// 	t_list	*list;
// 	char	*s1;
// 	char	*s2;
// 	char	*s3;

// 	list = NULL;
// 	s1 = ft_strdup("hello");
// 	s2 = ft_strdup("world");
// 	s3 = ft_strdup("hell");
// 	if(!s1 || !s2 || !s3)
// 		return (1);
// 	t_list	*n1;
// 	t_list	*n2;
// 	t_list	*n3;

// 	n1 = ft_lstnew(s1);
// 	n2 = ft_lstnew(s2);
// 	n3 = ft_lstnew(s3);
// 	if(!n1 || !n2 || !n3)
// 		return (1);
// 	ft_lstadd_back(&list, n1);
// 	ft_lstadd_back(&list, n2);
// 	ft_lstadd_back(&list, n3);
// 	printf("Before ft_lstiter:\n");
// 	print_list(list);
// 	ft_lstiter(list, to_upper);
// 	printf("After ft_lstiter(to_upper):\n");
// 	print_list(list);
// 	ft_lstclear(&list, free);
// 	return (0);
// }

// void to_upper(void *content)
// {
// 	char *str;

// 	str = (char *)content;
// 	while(*str)
// 	{
// 		*str = ft_toupper(*str);
// 		str++;
// 	}
// }

// void print_list(t_list *lst)
// {
// 	int	i;

// 	i = 0;
// 	while(lst)
// 	{
// 		printf("Node %d content:%s\n", i++, (char *)lst -> content);
// 		lst = lst -> next;
// 	}
// }