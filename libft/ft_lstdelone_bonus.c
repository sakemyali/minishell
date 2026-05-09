/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 08:08:50 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void*))
{
	if (lst == NULL)
		return ;
	if (del != NULL)
		(*del)(lst -> content);
	free (lst);
}

// #include <stdio.h>

// void del_content(void *content);

// int main(void)
// {
// 	char	*str;

// 	str = malloc(20);
// 	if(!str)
// 		return (1);
// 	ft_strlcpy(str, "Hello,world!", 20);
// 	t_list	*node;

// 	node = ft_lstnew(str);
// 	if(!node)
// 	{
// 		free(str);
// 		return (1);
// 	}
// 	printf("Before delone:%s\n", (char *)node -> content);
// 	ft_lstdelone(node, del_content);
// 	printf("node deleted successfully\n");
// 	return (0);
// }

// void del_content(void *content)
// {
// 	printf("Free content:%s\n", (char *)content);
// 	free(content);
// }