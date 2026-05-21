/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_cmd_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:19 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/13 12:21:22 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_quote(char *str, int *i, char *quote, char **result)
{
	if ((str[*i] == '\'' || str[*i] == '"') && *quote == 0)
	{
		*quote = str[*i];
		*result = char_join(*result, str[(*i)++]);
		return (1);
	}
	else if (str[*i] == *quote)
	{
		*quote = 0;
		*result = char_join(*result, str[(*i)++]);
		return (1);
	}
	return (0);
}

int	handle_exit_status(int *i, t_shell *shell, char **result)
{
	char	*exit_str;

	exit_str = ft_itoa(shell->last_status);
	*result = str_join_free(*result, exit_str);
	free(exit_str);
	*i += 2;
	return (1);
}

char	*get_brace_var(char *str, int *i)
{
	int		start;
	char	*name;

	(*i)++;
	start = *i;
	while (str[*i] && str[*i] != '}')
		(*i)++;
	name = ft_substr(str, start, *i - start);
	if (str[*i] == '}')
		(*i)++;
	return (name);
}

int	handle_variable(char *str, int *i, t_shell *shell, char **result)
{
	char	*name;
	char	*value;

	if (str[*i] == '{')
		name = get_brace_var(str, i);
	else
		name = get_var_name(str, i);
	if (!name)
		return (1);
	if (name[0] == '\0')
	{
		free(name);
		*result = char_join(*result, '$');
		return (1);
	}
	value = env_get(shell->env, name);
	if (!value)
		value = "";
	*result = str_join_free(*result, value);
	free(name);
	return (1);
}

int	handle_dollar(char *str, t_expand *st, t_shell *shell, char **result)
{
	if (str[st->i] != '$' || st->quote == '\'')
		return (0);
	if (str[st->i + 1] == '?')
		return (handle_exit_status(&st->i, shell, result));
	st->i++;
	return (handle_variable(str, &st->i, shell, result));
}
