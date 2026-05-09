/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:37 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 04:20:07 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (*s)
	{
		i++;
		s++;
	}
	return (i);
}

// #include <stdio.h>

// int main(void)
// {
// 	const char s[20] = "Hello,world!";
// 	size_t	i;

// 	i =	ft_strlen(s);
// 	printf("string length:%zu\n", i);
// 	return (0);
// }