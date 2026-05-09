/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:31 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 03:10:03 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	size_t	s_len;
	size_t	i;
	char	*copy;

	s_len = ft_strlen(s);
	copy = (char *)malloc(s_len + 1);
	if (copy == NULL)
	{
		return (NULL);
	}
	i = 0;
	while (s[i] != '\0')
	{
		copy[i] = s[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

// #include <stdio.h>

// int main(void)
// {
// 	const char *tests[]={
// 		"Hello,world!",
// 		"",
// 		"12345",
// 		"  aaaa  ",
// 		NULL
// 	};
// 	for(int i = 0; tests[i] != NULL; i++)
// 	{
// 		char *dup = ft_strdup(tests[i]);
// 		if(!dup)
// 		{
// 			printf("ft_strdup failed [%d]:\"%s\"\n", i, tests[i]);
// 			continue;
// 		}
// 		printf("Original :\"%s\"\n", tests[i]);
// 		printf("Duplicate:\"%s\"\n", dup);
// 		free(dup);
// 	}
// 	return (0);
// }
