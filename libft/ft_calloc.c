/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:56 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 21:30:15 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*p;

	if (nmemb == 0 || size == 0)
	{
		nmemb = 1;
		size = 1;
	}
	if (nmemb != 0 && size > ((size_t) - 1) / nmemb)
		return (NULL);
	p = malloc(nmemb * size);
	if (!p)
		return (NULL);
	ft_memset (p, 0, nmemb * size);
	return (p);
}

// #include <stdio.h>

// int main(void)
// {
// 	size_t count;
// 	size_t size;
// 	int *arr;

// 	count = 5;
// 	size = sizeof(int);
// 	arr = (int *)ft_calloc(count, size);

// 	if(!arr)
// 	{
// 		printf("ft_calloc failed:return (NULL)\n");
// 		return (1);
// 	}
// 	printf("ft_calloc(%zu, %zu) result:\n", count, size);
// 	for(size_t i = 0; i < count; i++)
// 	{
// 		printf("arr[%zu] = %d\n", i, arr[i]);
// 	}
// 	free(arr);
// 	return (0);
// }