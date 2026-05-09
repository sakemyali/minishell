/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 22:13:35 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 00:08:42 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	d = (unsigned char *)dest;
	s = (unsigned char *)src;
	if (d < s)
	{
		while (n--)
		{
			*d++ = *s++;
		}
	}
	else
	{
		d += (n - 1);
		s += (n - 1);
		while (n--)
		{
			*d-- = *s--;
		}
	}
	return (dest);
}

// #include <stdio.h>
// #include <string.h>

// int main(void)
// {
// 	char src1[30] = "1234567890abc";
// 	char src2[30] = "1234567890abc";
// 	printf("Before ft_memmove:%s\n", src1);
// 	ft_memmove(src1 + 3, src1, 8);
// 	printf("After ft_memmove:%s\n", src1);
// 	memmove(src2 + 3, src2, 8);
// 	printf("Standard memmove:%s\n", src2);
// 	if(ft_memcmp(src1, src2, 30) == 0)
// 		printf("ft_memmove works correctly!\n");
// 	else
// 		printf("ft_memmove does not match standard memmove.\n");
// 	return (0);
// }