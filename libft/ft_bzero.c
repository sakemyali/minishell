/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 11:11:36 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 17:12:39 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
}
// #include <stdio.h>

// int main(void)
// {
// 	char buf[10] = "12345";
// 	ft_bzero(buf, 2);
// 	for(int i = 0; i < 5; i++)
// 		printf("buf[%d] = %d\n", i, buf[i]);
// 	return (0);
// }
