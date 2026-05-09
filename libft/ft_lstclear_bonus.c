/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 08:22:23 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*ptr;

	if (lst == NULL)
		return ;
	while (*lst != NULL)
	{
		ptr = (*lst)-> next;
		ft_lstdelone (*lst, del);
		*lst = ptr;
	}
}

// #include <stdio.h>

// void del_content(void *content);
// void print_list(t_list *lst);

// int main(void)
// {
// 	t_list	*list;
// 	char	*s1;
// 	char	*s2;
// 	char	*s3;

// 	list = NULL;
// 	s1 = ft_strdup("Hello");
// 	s2 = ft_strdup("world");
// 	s3 = ft_strdup("Hell");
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
// 	printf("Before clear list:\n");
// 	print_list(list);
// 	ft_lstclear(&list, del_content);
// 	printf("After clear list:\n");
// 	if(list == NULL)
// 		printf("List is NULL(successfully).\n");
// 	else
// 		printf("List is not NULL!(Not success)\n");
// 	return (0);
// }

// void del_content(void *content)
// {
// 	printf("Free content:%s\n", (char *)content);
// 	free(content);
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