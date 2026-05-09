/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 08:58:20 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	size_t	i;
	size_t	j;
	char	*join;

	if (!s1 || !s2)
		return (NULL);
	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	join = malloc((s1_len + s2_len + 1) * sizeof(char));
	if (!join)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[i])
		join[j++] = s1[i++];
	i = 0;
	while (s2[i])
		join[j++] = s2[i++];
	join[j] = '\0';
	return (join);
}

// #include <stdio.h>

// int main(void)
// {
// 	char const *s1[]={
// 		"Hello,",
// 		"",
// 		"42",
// 		NULL
// 	};
// 	char const *s2[]={
// 		"world!",
// 		"aaa",
// 		"school",
// 		NULL
// 	};
// 	for(int i = 0; s1[i] != NULL && s2[i] != NULL; i++)
// 	{
// 		char *join;
// 		join = ft_strjoin(s1[i], s2[i]);
// 		if(join == NULL)
// 		{
// 			printf("test %d:ft_strjoin(\"%s\", \"%s\") failed\n",
// 					i + 1, s1[i], s2[i]);
// 		}
// 		else
// 		{
// 			printf("test %d:\"%s\" + \"%s\" = \"%s\"\n",
// 					i + 1, s1[i], s2[i], join);
// 			free(join);
// 		}
// 	}
// 	return (0);
// }
