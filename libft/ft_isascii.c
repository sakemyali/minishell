/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isascii.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:34 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 21:57:33 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isascii(int c)
{
	return (0 <= c && c <= 127);
}

// #include <stdio.h>

// int main(void)
// {
// 	char buf[5] = "a\n3]E";
// 	for(int i = 0; i < 5; i++)
// 	{
// 		printf("buf[%d] = '%c'(%d) -> %d\n", i, buf[i],
// 				buf[i], ft_isascii(buf[i]));
// 	}
// 	return (0);
// }