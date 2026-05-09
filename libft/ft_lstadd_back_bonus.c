/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/18 01:18:30 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*ptr;

	if (lst == NULL)
		return ;
	ptr = ft_lstlast(*lst);
	if (ptr == NULL)
		*lst = new;
	else
		ptr -> next = new;
}

// #include <stdio.h>

// void print_list(t_list *lst);

// int main(void)
// {
// 	t_list	*list;
// 	t_list	*node1;
//     t_list	*node2;
// 	t_list	*node3;

// 	list = NULL;
// 	node1 = ft_lstnew("Hello");
// 	node2 = ft_lstnew("world");
// 	node3 = ft_lstnew("Hell");
// 	if(!node1 || !node2 || !node3)
// 	{
// 		printf("Failed\n");
// 		return (1);
// 	}
// 	ft_lstadd_back(&list, node1);
// 	ft_lstadd_back(&list, node2);
// 	ft_lstadd_back(&list, node3);
// 	print_list(list);
// 	free(node1);
// 	free(node2);
// 	free(node3);
// 	return (0);
// }

// void print_list(t_list *lst)
// {
// 	int	i;

// 	i = 0;
// 	while(lst)
// 	{
// 		printf("node %d:%s\n", i++, (char *)lst -> content);
// 		lst = lst -> next;
// 	}
// }