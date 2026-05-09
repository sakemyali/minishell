/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:07 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 21:49:23 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalnum(int c)
{
	return (ft_isalpha(c) || ft_isdigit(c));
}

// #include <stdio.h>

// int main(void)
// {
// 	char buf[5] = "ab3D5";
// 	for(int i = 0; i < 5; i++)
// 	{
// 		printf("buf[%d] = '%c' -> %d\n", i, buf[i], ft_isalnum(buf[i]));
// 	}
// 	return (0);
// }
