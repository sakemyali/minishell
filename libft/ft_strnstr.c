/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:43 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 06:41:02 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	if (*little == '\0')
		return ((char *)big);
	i = 0;
	while (big[i] != '\0' && i < len)
	{
		j = 0;
		while (little[j] != '\0' && i + j < len && big[i + j] == little[j])
		{
			j++;
		}
		if (little[j] == '\0')
			return ((char *)(big + i));
		i++;
	}
	return (NULL);
}

// #include <stdio.h>

// void test(const char *haystack, const char *needle, size_t len);

// int main(void)
// {
// 	test("Hello,world!", "world", 13);
// 	test("Hello,world!", "world", 5);
// 	test("abcde", "xyz", 6);
// 	test("", "", 0);
// 	test("abc", "c", 2);
// 	return (0);
// }

// void test(const char *haystack, const char *needle, size_t len)
// {
// 	const char *result;

// 	result = ft_strnstr(haystack, needle, len);
// 	printf("haystack:\"%s\"\n", haystack);
// 	printf("needle:\"%s\"\n",needle);
// 	printf("len:%zu\n",len);
// 	if(result)
// 		printf("Found at:\"%s\"\n",result);
// 	else
// 		printf("not Found\n");
// }