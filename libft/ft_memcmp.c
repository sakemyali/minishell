/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:20 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 23:03:02 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*ptr1;
	const unsigned char	*ptr2;
	size_t				i;

	ptr1 = (const unsigned char *)s1;
	ptr2 = (const unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (ptr1[i] != ptr2[i])
			return (ptr1[i] - ptr2[i]);
		i++;
	}
	return (0);
}

// #include <stdio.h>

// int main(void)
// {
// 	const char s1[] = "Hello, world!";
// 	const char s2[] = "Hell, world!";
// 	size_t n;
// 	int result;

// 	n = 3;
// 	result = ft_memcmp(s1, s2, n);
// 	if(result == 0)
// 	{
// 		printf("ft_memcmp:\"%s\" and \"%s\" equal "
// 				"in the first %zu bytes\n", s1, s2, n);
// 	}else if(result < 0)
// 	{
// 		printf("ft_memcmp:\"%s\" is less than \"%s\" "
// 				"in the first %zu bytes\n", s1, s2, n);
// 	}else
// 	{
// 		printf("ft_memcmp:\"%s\" is greater than \"%s\" "
// 				"in the first %zu bytes\n", s2, s1, n);
// 	}
// 	return (0);
// }