/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:43 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 06:47:24 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	const char	*last_c;

	last_c = NULL;
	while (*s)
	{
		if (*s == (char)c)
			last_c = s;
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return ((char *)last_c);
}

// #include <stdio.h>

// void test(const char *s, int c)
// {
// 	const char *result;

// 	result = ft_strrchr(s, c);
// 	printf("Input:\"%s\"\n", s);
// 	printf("char:'%c'\n", (char)c);
// 	if(result)
// 		printf("Found at:\"%s\"\n", result);
// 	else
// 		printf("not Found\n");
// }
// int main(void)
// {
// 	test("Hello,world!", 'o');
// 	test("Hello,world!", 'x');
// 	test("abcabcabc", 'c');
// 	test("", 'a');
// 	test("abc", '\0');
// 	return (0);
// }