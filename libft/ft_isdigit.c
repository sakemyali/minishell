/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:12 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 21:44:03 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isdigit(int c)
{
	if ('0' <= c && c <= '9')
		return (1);
	else
		return (0);
}

// #include <stdio.h>

// int main(void)
// {
// 	char buf[5] = "a23DE";
// 	for(int i = 0; i < 5; i++)
// 	{
// 		printf("buf[%d] = '%c' -> %d\n", i, buf[i], ft_isdigit(buf[i]));
// 	}
// 	return (0);
// }