/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 22:29:31 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	s_len;
	char	*substr;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (s_len <= start)
		return (ft_strdup(""));
	if (s_len - start < len)
		len = s_len - start;
	substr = malloc((len + 1) * sizeof(char));
	if (!substr)
		return (NULL);
	i = 0;
	while (i < len)
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[len] = '\0';
	return (substr);
}

// #include <stdio.h>

// void test(const char *s, unsigned int start, size_t len, int test_num);

// int main(void)
// {
// 	test("Hello,world!", 0 , 5, 1);
// 	test("Hello,world!", 7, 5, 2);
// 	test("Hello", 2, 5, 3);
// 	test("test",4, 2, 4);
// 	test("test", 10, 5, 5);
// 	test("", 0, 4, 6);
// 	test(NULL, 0, 5, 7);
// 	return (0);
// }

// void test(const char *s, unsigned int start, size_t len, int test_num)
// {
// 	char *sub;

// 	sub = ft_substr(s, start, len);
// 	if(sub)
// 	{
// 		printf("test%d:\n", test_num);
// 		printf("Input string:\"%s\"\n", s);
// 		printf("start:%u\n", start);
// 		printf("length:%zu\n", len);
// 		printf("substring:\"%s\"\n",sub);
// 		free(sub);
// 	}
// 	else
// 	{
// 		printf("test%d:\n", test_num);
// 		printf("Input string:\"%s\"\n", s ? s : "NULL");
// 		printf("start:%u\n", start);
// 		printf("length:%zu\n", len);
// 		printf("substring:NULL\n");
// 		free(sub);
// 	}
// }