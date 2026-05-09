/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 22:13:35 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 21:59:03 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isprint(int c)
{
	return (32 <= c && c <= 126);
}

// #include <stdio.h>

// int main(void)
// {
// 	char buf[5] = "a\n3\tE";
// 	for(int i = 0; i < 5; i++)
// 	{
// 		printf("buf[%d] = '%c'(%d) -> %d\n", i, buf[i],
// 				buf[i], ft_isprint(buf[i]));
// 	}
// 	return (0);
// }