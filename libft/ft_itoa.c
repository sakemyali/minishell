/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:56 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/16 22:22:57 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_strrev(char *str)
{
	size_t	i;
	size_t	j;
	char	tmp;

	i = 0;
	j = 0;
	if (!str)
		return ;
	while (str[i])
		i++;
	if (i == 0)
		return ;
	i--;
	while (j < i)
	{
		tmp = str[j];
		str[j] = str[i];
		str[i] = tmp;
		j++;
		i--;
	}
}

static size_t	ft_len(long n)
{
	size_t	len;

	if (n <= 0)
		len = 1;
	else
		len = 0;
	while (n != 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static size_t	digitsrev(char *str, long n)
{
	size_t	i;

	i = 0;
	if (n == 0)
	{
		str[i++] = '0';
		return (i);
	}
	if (n < 0)
	{
		n = -n;
		str[i++] = '-';
	}
	while (n > 0)
	{
		str[i++] = '0' + (n % 10);
		n /= 10;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	long	nb;
	size_t	len;
	char	*str;
	size_t	i;

	nb = n;
	len = ft_len(nb);
	i = 0;
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	i = digitsrev(str, nb);
	str[i] = '\0';
	if (str[0] == '-')
		ft_strrev(str + 1);
	else
		ft_strrev(str);
	return (str);
}

// #include <stdio.h>

// int main(void)
// {
// 	int tests[] = {
// 		0,
// 		42,
// 		-42,
// 		12345,
// 		-12345,
// 		-2147483648,
// 		2147483647,
// 		9999999,
// 	};
// 	size_t num_tests = sizeof(tests) / sizeof(tests[0]);
// 	for(size_t i = 0; i < num_tests; i++)
// 	{
// 		char *result = ft_itoa(tests[i]);
// 		if(result == NULL)
// 			printf("ft_itoa(%d) = NULL(malloc failed)\n", tests[i]);
// 		else
// 		{
// 			printf("ft_itoa(%d) = \"%s\"\n", tests[i], result);
// 			free(result);
// 		}
// 	}
// 	return (0);
// }