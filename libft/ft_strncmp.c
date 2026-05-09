/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 06:59:20 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 06:33:50 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	while ((unsigned char)s1[i] == (unsigned char)s2[i] && i < n)
	{
		if (s1[i] == '\0')
			break ;
		i++;
	}
	if (i == n)
		return (0);
	else
		return ((int)((unsigned char)s1[i] - (unsigned char)s2[i]));
}

// #include <stdio.h>

// void test(const char *s1, const char *s2, size_t n, int test_num);

// int main(void)
// {
// 	test("abc", "abc" , 3, 1);
// 	test("abc", "abd", 2, 2);
// 	test("abc", "abd", 3, 3);
// 	test("abc", "ab", 3, 4);
// 	test("ab", "abc", 3, 5);
// 	test("abc", "abc", 0, 6);
// 	test("", "", 1, 8);
// 	test("", "abc", 1, 9);
// 	test("abc", "", 1, 10);
// 	return (0);
// }
// void test(const char *s1, const char *s2, size_t n, int test_num)
// {
// 	int result;

// 	result = ft_strncmp(s1, s2, n);
// 	printf("test %d:ft_strncmp(\"%s\", \"%s\", %zu) = %d\n",
// 	test_num, s1, s2, n, result);
// }