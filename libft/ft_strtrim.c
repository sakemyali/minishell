/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:43 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 06:58:11 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	char		*ptr;
	char const	*start;
	size_t		len;

	if (s1 == NULL)
		return (NULL);
	if (set != NULL)
	{
		while (*s1 && ft_strchr(set, *s1))
			s1++;
	}
	len = 0;
	len = ft_strlen(s1);
	if (set != NULL)
	{
		while (0 < len && ft_strchr(set, s1[len - 1]))
			len--;
	}
	start = s1;
	ptr = ft_substr(start, 0, len);
	if (ptr == NULL)
		return (NULL);
	return (ptr);
}

// #include <stdio.h>

// void test(const char *s1, const char *set, int test_num);

// int main(void)
// {
// 	test("  Hello  ", " ", 1);
// 	test("aaahelloaaaabbbaaaaa", "ab", 2);
// 	test("abcabcabcabcabc", "abc", 3);
// 	test("aaabbbcc", "xyz", 4);
// 	test("", "xyz", 5);
// 	test("   ", " ", 6);
// 	return (0);
// }

// void test(const char *s1, const char *set, int test_num)
// {
// 	char *trim;

// 	trim = ft_strtrim(s1, set);
// 	if(trim)
// 	{
// 		printf("test %d:\n", test_num);
// 		printf("Input:\"%s\"\n", s1);
// 		printf("trim set\"%s\"\n", set);
// 		printf("result:\"%s\"\n", trim);
// 		free(trim);
// 	}
// 	else
// 	{
// 		printf("test %d:\n", test_num);
// 		printf("Input:\"%s\"\n", s1);
// 		printf("trim set\"%s\"\n", set);
// 		printf("result:NULL\n");
// 	}
// }