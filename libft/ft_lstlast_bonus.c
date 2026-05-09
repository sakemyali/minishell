/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 07:51:23 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (lst == NULL)
		return (NULL);
	while (lst -> next != NULL)
		lst = lst -> next;
	return (lst);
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
// 	ft_lstadd_back(&list, node1);
// 	ft_lstadd_back(&list, node2);
// 	ft_lstadd_back(&list, node3);
// 	t_list	*last;

// 	last = ft_lstlast(list);
// 	if(last)
// 		printf("last node content:%s\n", (char *)last -> content);
// 	else
// 		printf("list is empty.\n");
// 	free(node1);
// 	free(node2);
// 	free(node3);
// 	return (0);
// }