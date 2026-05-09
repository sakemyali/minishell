/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:43 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 23:05:49 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	word_count(const char *str, char c);
static char	*fill_word(const char *str, int start, int end);
static void	*ft_free(char **strs, int count);
static void	ft_initiate_vars(size_t *i, int *j, int *s_word);

char	**ft_split(char const *s, char c)
{
	char	**res;
	size_t	i;
	int		j;
	int		s_word;

	ft_initiate_vars (&i, &j, &s_word);
	res = ft_calloc ((word_count(s, c) + 1), sizeof(char *));
	if (!res)
		return (NULL);
	while (i <= ft_strlen(s))
	{
		if (s[i] != c && s_word < 0)
			s_word = i;
		else if ((s[i] == c || i == ft_strlen(s)) && s_word >= 0)
		{
			res[j] = fill_word(s, s_word, i);
			if (!(res[j]))
				return (ft_free(res, j));
			s_word = -1;
			j++;
		}
		i++;
	}
	return (res);
}

static int	word_count(const char *str, char c)
{
	int	count;
	int	x;

	count = 0;
	x = 0;
	while (*str)
	{
		if (*str != c && x == 0)
		{
			x = 1;
			count++;
		}
		else if (*str == c)
			x = 0;
		str++;
	}
	return (count);
}

static char	*fill_word(const char *str, int start, int end)
{
	char	*word;
	int		i;

	i = 0;
	word = malloc ((end - start + 1) * sizeof(char));
	if (!word)
		return (NULL);
	while (start < end)
	{
		word[i] = str[start];
		i++;
		start++;
	}
	word[i] = 0;
	return (word);
}

static void	*ft_free(char **strs, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free (strs[i]);
		i++;
	}
	free (strs);
	return (NULL);
}

static void	ft_initiate_vars(size_t *i, int *j, int *s_word)
{
	*i = 0;
	*j = 0;
	*s_word = -1;
}

// #include <stdio.h>

// void print_split(char **split);
// void free_split(char **split);

// int main(void)
// {
// 	char *s1 = "Hello , world!";
// 	char *s2 = "  Hell o,  w o r l d!";
// 	char *s3 = "";
// 	char *s4 = "-------";
// 	char *s5 = NULL;
// 	char delimiter = ' ';
// 	char **result;
// 	//test1
// 	printf("test1:\n");
// 	result = ft_split(s1, delimiter);
// 	print_split(result);
// 	free_split(result);
// 	//test2
// 	printf("test2:\n");
// 	result = ft_split(s2, delimiter);
// 	print_split(result);
// 	free_split(result);
// 	//test3
// 	printf("test3:\n");
// 	result = ft_split(s3, delimiter);
// 	print_split(result);
// 	free_split(result);
// 	//test4
// 	printf("test4:\n");
// 	result = ft_split(s4, delimiter);
// 	print_split(result);
// 	free_split(result);
// 	//test5
// 	printf("test5:\n");
// 	result = ft_split(s5, delimiter);
// 	print_split(result);
// 	free_split(result);
// 	return (0);
// }
// void print_split(char **split)
// {
// 	int i;

// 	i = 0;
// 	while(split[i])
// 	{
// 		printf("split[%d]:\"%s\"\n", i, split[i]);
// 		i++;
// 	}
// }

// void free_split(char **split)
// {
// 	int	i;

// 	i = 0;
// 	while(split[i])
// 	{
// 		free(split[i]);
// 		i++;
// 	}
// 	free(split);
// }
