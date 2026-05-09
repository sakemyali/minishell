/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 19:45:14 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_toupper(int c)
{
	if ('a' <= c && c <= 'z')
		return (c - 32);
	return (c);
}

// #include <stdio.h>

// int main(void)
// {
// 	char test_chars[] = {'a', 'z', 'A', '2', '@'};
// 	for(int i = 0; i < 5; i++)
// 	{
// 		int c = test_chars[i];
// 		printf("ft_toupper('%c') = '%c' (%d)\n", c,
// 				ft_toupper(c), ft_toupper(c));
// 	}
// }