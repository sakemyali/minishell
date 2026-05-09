/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:34 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 21:41:35 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalpha(int c)
{
	if (('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z'))
		return (1);
	else
		return (0);
}

// #include <stdio.h>

// int main(void)
// {
// 	char buf[5] = "ab3DE";
// 	for(int i = 0; i < 5; i++)
// 	{
// 		printf("buf[%d] = '%c' -> %d\n", i, buf[i], ft_isalpha(buf[i]));
// 	}
// 	return (0);
// }