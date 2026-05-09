/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:56 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 04:30:36 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	unsigned int	len;
	unsigned int	i;
	char			*ans;

	if (!s || !f)
		return (NULL);
	len = ft_strlen(s);
	ans = malloc((len + 1) * sizeof(char));
	if (!ans)
		return (NULL);
	i = 0;
	while (i < len)
	{
		ans[i] = (*f)(i, s[i]);
		i++;
	}
	ans[i] = '\0';
	return (ans);
}

// #include <stdio.h>

// char to_upper_even(unsigned int i, char c);
// char to_lower_odd(unsigned int i, char c);

// int main(void)
// {
// 	const char *origin = "Hello,world!";

// 	//even number is up
// 	char *result1 = ft_strmapi(origin, to_upper_even);
// 	if(result1)
// 	{
// 		printf("origin:\"%s\"\n", origin);
// 		printf("result1:\"%s\"\n", result1);
// 		free(result1);
// 	}
// 	//odd number is low

// 	char *result2 = ft_strmapi(origin, to_lower_odd);
// 	if(result2)
// 	{
// 		printf("result2:\"%s\"\n", result2);
// 		free(result2);
// 	}
// 	return (0);
// }

// char to_upper_even(unsigned int i, char c)
// {
// 	if(i % 2 == 0)
// 		return (char)ft_toupper(c);
// 	return (c);
// }

// char to_lower_odd(unsigned int i, char c)
// {
// 	if(i % 2 != 0)
// 		return (char)ft_tolower(c);
// 	return (c);
// }