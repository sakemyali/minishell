/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:48 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 19:48:39 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_tolower(int c)
{
	if ('A' <= c && c <= 'Z')
		return (c + 32);
	return (c);
}

// #include <stdio.h>

// int main(void)
// {
// 	char test_chars[] = {'A', 'Z', 'a', '2', '@'};
// 	for(int i = 0; i < 5; i++)
// 	{
// 		int c = test_chars[i];
// 		printf("ft_tolower('%c') = '%c' (%d)\n", c,
// 				ft_tolower(c), ft_tolower(c));
// 	}
// }