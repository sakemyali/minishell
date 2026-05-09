/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:56 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 22:14:03 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *str)
{
	int	result;
	int	sign;
	int	i;

	result = 0;
	sign = 1;
	i = 0;
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'
		|| str[i] == '\v' || str[i] == '\f' || str[i] == '\r')
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result * sign);
}

// #include <stdio.h>

// int main(void)
// {
// 	const char *tests[] = {
// 		"42",
// 		"   -123",
// 		"+789",
// 		"0012345",
// 		"abcd",
// 		"123abc",
// 		"     +0",
// 		"+5",
// 		"-5",
// 		"+-5",
// 		"-+5",
// 		"--5",
// 		"++5",
// 		"---++1ab23",
// 		"-2147483648",
// 		"2147483647",
// 		"99999999999999",
// 		NULL
// 	};
// 	for(int i = 0; tests[i] != NULL; i++)
// 	{
// 		int result = ft_atoi(tests[i]);
// 		printf("ft_atoi(\"%s\") = %d\n", tests[i], result);
// 	}
// 	return (0);
// }