/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 23:41:48 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*ptr;

	ptr = (t_list *)malloc(sizeof(t_list));
	if (!ptr)
		return (NULL);
	ptr -> content = content;
	ptr -> next = NULL;
	return (ptr);
}

// #include <stdio.h>

// int main(void)
// {
// 	int num;
// 	t_list *node1;

// 	num = 42;
// 	node1 = ft_lstnew(&num);
// 	if(node1)
// 	{
// 		printf("test1:content(int) = %d\n", *(int *)(node1->content));
// 		free(node1);
// 	}
// 	else
// 		printf("test1:Failed\n");
// 	char *str = "Hello,world!";
// 	t_list *node2;
// 	node2 = ft_lstnew(str);
// 	if(node2)
// 	{
// 		printf("test2:content(string) = %s\n", (char *)(node2 -> content));
// 		free(node2);
// 	}
// 	else
// 		printf("test3:Failed\n");
// 	t_list *node3;
// 	node3 = ft_lstnew(NULL);
// 	if(node3)
// 	{
// 		printf("test3:content = %p(NULL)\n", node3->content);
// 		free(node3);
// 	}
// 	else
// 		printf("test3:Failed");
// 	return (0);
// }