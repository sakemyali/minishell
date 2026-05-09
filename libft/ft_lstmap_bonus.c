/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 09:46:35 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_list;
	t_list	*new_obj;
	void	*f_content;

	if (!lst || !f || !del)
		return (NULL);
	new_list = NULL;
	while (lst)
	{
		f_content = f(lst -> content);
		new_obj = ft_lstnew (f_content);
		if (!new_obj)
		{
			del(f_content);
			ft_lstclear (&new_list, del);
			return (NULL);
		}
		ft_lstadd_back (&new_list, new_obj);
		lst = lst->next;
	}
	return (new_list);
}

// #include <stdio.h>

// void *to_upper_copy(void *content);
// void del_content(void *content);
// void print_list(t_list *lst);

// int main(void)
// {
// 	t_list	*original;
// 	t_list	*map;

// 	original = NULL;
// 	map = NULL;
// 	char	*s1;
// 	char	*s2;
// 	char	*s3;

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
// 	ft_lstadd_back(&original, n1);
// 	ft_lstadd_back(&original, n2);
// 	ft_lstadd_back(&original, n3);
// 	map = ft_lstmap(original, to_upper_copy, del_content);
// 	printf("original list:\n");
// 	print_list(original);
// 	printf("map list(to_upper):\n");
// 	print_list(map);
// 	ft_lstclear(&original, free);
// 	ft_lstclear(&map, free);
// 	return (0);
// }

// void *to_upper_copy(void *content)
// {
// 	char	*str;
// 	char	*copy;
// 	str = (char *) content;
// 	copy = ft_strdup(str);
// 	if(!copy)
// 		return (NULL);
// 	for(int i = 0; copy[i]; i++)
// 		copy[i] = ft_toupper(copy[i]);
// 	return (copy);
// }

// void del_content(void *content)
// {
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