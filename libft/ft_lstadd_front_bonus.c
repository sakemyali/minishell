/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 07:27:52 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (new == NULL)
		return ;
	new -> next = *lst;
	*lst = new;
}

// #include <stdio.h>

// void print_list(t_list *lst);

// int main(void)
// {
// 	t_list *list;
// 	t_list *node1;
// 	t_list *node2;

// 	list = NULL;
// 	node1 = ft_lstnew("world");
// 	node2 = ft_lstnew("hello");
// 	if(!node1 || !node2)
// 	{
// 		printf("failed\n");
// 		return (1);
// 	}
// 	ft_lstadd_front(&list, node1);
// 	ft_lstadd_front(&list, node2);
// 	print_list(list);
// 	free(node1);
// 	free(node2);
// 	return (0);
// }n f

// void print_list(t_list *lst)
// {
// 	int i;

// 	i = 0;
// 	while(lst)
// 	{
// 		printf("Node %d conten:%s\n", i++, (char *)lst->content);
// 		lst = lst -> next;
// 	}
// }
