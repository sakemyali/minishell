/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 22:13:35 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 17:17:23 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	d = (unsigned char *)dest;
	s = (const unsigned char *)src;
	while (n > 0)
	{
		*d = *s;
		d++;
		s++;
		n--;
	}
	return (dest);
}

// #include <stdio.h>
// #include <string.h>

// int main(void)
// {
// 	char src[] = "Hello,world!";
// 	char dest1[20];
// 	char dest2[20];

// 	ft_memset(dest1, '-', sizeof(dest1));
// 	ft_memset(dest2, '-', sizeof(dest2));
// 	ft_memcpy(dest1, src, 13);
// 	memcpy(dest2, src, 13);
// 	printf("src:%s\n",src);
// 	printf("dest1(ft_memcpy):%s\n", dest1);
// 	printf("dest2(memcpy):%s\n", dest2);
// 	if(memcmp(dest1, dest2, 13) == 0)
// 		printf("ft_memcpy works correctly!\n");
// 	else
// 		printf("ft_memcpy does not work\n");
// 	return (0);
// }
