/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:29 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 02:43:03 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

// #include <stdio.h>

// int main(void)
// {
// 	const char *s = "Hello,world!";
// 	int test_chars[] = {'H', 'w', '!', 'a', '\0'};
// 	size_t num_tests = sizeof(test_chars) / sizeof(test_chars[0]);

// 	for(size_t i = 0; i < num_tests; i++)
// 	{
// 		char c;
// 		char *result;

// 		c = test_chars[i];
// 		result = ft_strchr(s, c);
// 		if(result)
// 			printf("ft_strchr:Found '%c' in \"%s\" at position %ld\n",
// 			c, s, result - s);
// 		else
// 			printf("ft_strchr:Character '%c' is not found in \"%s\".\n", c, s);
// 	}
// 	return (0);
// }