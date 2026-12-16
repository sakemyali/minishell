/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_export.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:10 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/29 21:07:45 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	parse_key_value(char *str, char **key, char **value)
{
	char	*equal;

	equal = ft_strchr(str, '=');
	if (!equal)
	{
		*key = str;
		*value = NULL;
		return (0);
	}
	*key = ft_substr(str, 0, equal - str);
	*value = ft_strdup(equal + 1);
	return (1);
}

int	export_error(char *key, char *value, int has_equal, char *str)
{
	if (has_equal)
	{
		free(key);
		free(value);
	}
	write(2, "export: '", 9);
	write(2, str, ft_strlen(str));
	write(2, "': not a valid identifier\n", 26);
	return (1);
}

int	check_identifier(char *key, char *str, int has_equal, char *value)
{
	int	i;

	if (!key[0] || (!ft_isalpha(key[0]) && key[0] != '_'))
		return (export_error(key, value, has_equal, str));
	i = 1;
	while (key[i])
	{
		if (!ft_isalnum(key[i]) && key[i] != '_')
			return (export_error(key, value, has_equal, str));
		i++;
	}
	return (0);
}

void	free_key_value(char *key, char *value, int has_equal)
{
	if (has_equal)
	{
		free(key);
		free(value);
	}
}

int	export_var(t_shell *shell, char *str)
{
	char	*key;
	char	*value;
	int		has_equal;
	t_env	*node;

	has_equal = parse_key_value(str, &key, &value);
	if (check_identifier(key, str, has_equal, value))
		return (1);
	node = shell->env;
	while (node && ft_strcmp(node->key, key))
		node = node->next;
	if (has_equal || !node)
		env_set(&shell->env, key, value);
	free_key_value(key, value, has_equal);
	return (0);
}
