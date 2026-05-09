/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 19:49:15 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 19:34:08 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	src_len;

	src_len = ft_strlen(src);
	if (src_len + 1 <= size)
		ft_memcpy(dst, src, src_len + 1);
	else if (size > 0 && src_len + 1 > size)
	{
		ft_memcpy(dst, src, size - 1);
		dst[size - 1] = '\0';
	}
	return (src_len);
}

// #include <stdio.h>

// int main(void)
// {
// 	char dest[20];
// 	char src[] = "Hello,world!";
// 	size_t	result;

// 	//buf's size is sufficient
// 	result = ft_strlcpy(dest, src, sizeof(dest));
// 	printf("Copied string:\"%s\"\n", dest);
// 	printf("string length:%zu\n", result);
// 	//buf's size is shortage
// 	char dest_shortage[6];
// 	result = ft_strlcpy(dest_shortage, src, sizeof(dest_shortage));
// 	printf("Copied string:\"%s\"\n", dest_shortage);
// 	printf("string length:%zu\n", result);
// 	//buf's size is 0
// 	char dest_0[10]  = "initial";
// 	result = ft_strlcpy(dest_0, src, 0);
// 	printf("Copied string:\"%s\"\n", dest_0);
// 	printf("string length:%zu\n", result);
// 	return (0);
// }