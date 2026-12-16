/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:10 by yarikawa          #+#    #+#             */
/*   Updated: 2026/04/29 11:05:40 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*env_new(char *key, char *value)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = key;
	node->value = value;
	node->next = NULL;
	return (node);
}

void	env_add_back(t_env **env, t_env *new)
{
	t_env	*tmp;

	if (!*env)
	{
		*env = new;
		return ;
	}
	tmp = *env;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

t_env	*create_env_node(char *str)
{
	char	*equal;
	char	*key;
	char	*value;

	equal = ft_strchr(str, '=');
	if (!equal)
	{
		key = ft_strdup(str);
		value = NULL;
	}
	else
	{
		key = ft_substr(str, 0, equal - str);
		value = ft_strdup(equal + 1);
	}
	return (env_new(key, value));
}

void	env_set(t_env **env, char *key, char *value)
{
	t_env	*tmp;
	char	*key_dup;
	char	*value_dup;

	tmp = *env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->key, key))
		{
			free(tmp->value);
			if (value)
				tmp->value = ft_strdup(value);
			else
				tmp->value = NULL;
			return ;
		}
		tmp = tmp->next;
	}
	key_dup = ft_strdup(key);
	if (value)
		value_dup = ft_strdup(value);
	else
		value_dup = NULL;
	env_add_back(env, env_new(key_dup, value_dup));
}

char	*env_get(t_env *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
		{
			if (env->value)
				return (env->value);
			else
				return ("");
		}
		env = env->next;
	}
	return ("");
}
