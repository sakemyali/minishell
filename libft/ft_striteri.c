/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:25:56 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 09:56:44 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char*))
{
	unsigned int	i;

	if (!s || !f)
		return ;
	i = 0;
	while (s[i])
	{
		(*f)(i, &s[i]);
		i++;
	}
}

// #include <stdio.h>

// void to_lowercase(unsigned int i, char *c);
// void to_uppercase(unsigned int i, char *c);
// void format_index(unsigned int i, char *c);

// int main(void)
// {
// 	char str1[] = "HELLO,world!";
// 	char str2[] = "hello,WORLD!";
// 	char str3[] = "HELLO,WORLD!";
// 	//tolower
// 	printf("Before str1:\"%s\"\n", str1);
// 	ft_striteri(str1, to_lowercase);
// 	printf("After  str1:\"%s\"\n", str1);
// 	//toupper
// 	printf("Before str2:\"%s\"\n", str2);
// 	ft_striteri(str2, to_uppercase);
// 	printf("After  str2:\"%s\"\n", str2);
// 	//format index %2==0 -> up , %2!= -> low
// 	printf("Before str3:\"%s\"\n", str3);
// 	ft_striteri(str3, format_index);
// 	printf("After  str3:\"%s\"\n", str3);
// 	return (0);
// }

// void to_lowercase(unsigned int i, char *c)
// {
// 	(void)i; //not use i -> cast void to prevent from caution
// 	*c = ft_tolower(*c);
// }

// void to_uppercase(unsigned int i, char *c)
// {
// 	(void)i; //not use i -> cast void to prevent from caution
// 	*c = ft_toupper(*c);
// }

// void format_index(unsigned int i, char *c)
// {
// 	if(i % 2 == 0)
// 		*c = ft_toupper(*c);
// 	else
// 		*c = ft_tolower(*c);
// }
