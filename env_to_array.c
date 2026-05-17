/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_to_array.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:13 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/26 07:39:03 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	env_size(t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		i++;
		env = env->next;
	}
	return (i);
}

char	**alloc_env_array(int size)
{
	char	**arr;

	arr = malloc(sizeof(char *) * (size + 1));
	return (arr);
}

char	*build_env_entry(t_env *tmp)
{
	int		key_len;
	int		var_len;
	char	*res;

	key_len = ft_strlen(tmp->key);
	if (tmp->value)
		var_len = ft_strlen(tmp->value);
	else
		var_len = 0;
	res = malloc(key_len + var_len + 2);
	if (!res)
		return (NULL);
	ft_strlcpy(res, tmp->key, key_len + 1);
	res[key_len] = '=';
	if (tmp->value)
		ft_strlcpy(res + key_len + 1, tmp->value, var_len + 1);
	else
		res[key_len + 1] = '\0';
	return (res);
}

int	fill_env_array(char **arr, t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		arr[i] = build_env_entry(env);
		if (!arr[i])
		{
			while (i > 0)
				free(arr[--i]);
			free(arr);
			return (1);
		}
		env = env->next;
		i++;
	}
	arr[i] = NULL;
	return (0);
}

char	**env_to_array(t_env *env)
{
	char	**arr;
	int		size;

	size = env_size(env);
	arr = alloc_env_array(size);
	if (!arr)
		return (NULL);
	fill_env_array(arr, env);
	return (arr);
}
