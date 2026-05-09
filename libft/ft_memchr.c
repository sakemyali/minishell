/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 22:13:35 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 22:43:40 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*ptr;
	size_t				i;

	ptr = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == (unsigned char)c)
			return ((void *)(ptr + i));
		i++;
	}
	return (NULL);
}

// #include <stdio.h>

// int main(void)
// {
// 	const char data[] = "Hello, world!";
// 	int c;
// 	size_t n;
// 	void *result;

// 	c = 'l';
// 	n = ft_strlen(data);
// 	result = ft_memchr(data, c, n);
// 	if(result)
// 	{
// 		printf("Character '%c' found at position: %ld\n", c,
// 				(char *)result - data);
// 		printf("String from that point: \"%s\"\n", (char *)result);
// 	}
// 	else
// 	{
// 		printf("Charcter '%c' not found in the first %zu bytes.\n", c, n);
// 	}
// 	return (0);
// }