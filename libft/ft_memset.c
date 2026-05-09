/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 22:13:35 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 00:18:33 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	*str;
	unsigned char	cvalue;
	size_t			i;

	str = (unsigned char *)s;
	cvalue = (unsigned char)c;
	i = 0;
	while (i < n)
	{
		*str = cvalue;
		str++;
		i++;
	}
	return (s);
}

// #include <stdio.h>
// #include <string.h>

// int main(void)
// {
// 	char buf1[20] = "Hello,world!";
// 	char buf2[20] = "Hello,world!";
// 	size_t	n;
// 	int		c;

// 	n = 5;
// 	c = '*';
// 	ft_memset(buf1, c, n);
// 	memset(buf2, c, n);
// 	printf("ft_memset:%s\n", buf1);
// 	printf("memset:%s\n", buf2);
// 	if(ft_memcmp(buf1, buf2, sizeof(buf1)) == 0)
// 		printf("ft_memset works correctly!\n");
// 	else
// 		printf("ft_memset does not match standard memset.\n");
// 	return (0);
// }