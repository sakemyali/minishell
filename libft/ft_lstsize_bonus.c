/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 07:44:21 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int	n;

	if (!lst)
		return (0);
	n = 1;
	while (lst -> next != NULL)
	{
		n++;
		lst = lst -> next;
	}
	return (n);
}

// #include <stdio.h>

// int main(void)
// {
// 	t_list	*list;
// 	t_list	*node1;
// 	t_list	*node2;
// 	t_list	*node3;

// 	list = NULL;
// 	node1 = ft_lstnew("first");
// 	node2 = ft_lstnew("second");
// 	node3 = ft_lstnew("third");
// 	if(!node1 || !node2 || !node3)
// 	{
// 		printf("Failed");
// 		return (1);
// 	}
// 	ft_lstadd_front(&list, node3);
// 	ft_lstadd_front(&list, node2);
// 	ft_lstadd_front(&list, node1);
// 	int size;

// 	size = ft_lstsize(list);
// 	printf("list size:%d\n", size);
// 	free(node1);
// 	free(node2);
// 	free(node3);
// 	return (0);
// }