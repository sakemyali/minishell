/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:19 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 17:47:45 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_var(char *str, t_shell *shell)
{
	t_expand	st;
	char		*result;

	st.i = 0;
	st.quote = 0;
	result = ft_strdup("");
	while (str[st.i])
	{
		if (handle_quote(str, &st.i, &st.quote, &result))
			continue ;
		else if (handle_dollar(str, &st, shell, &result))
			continue ;
		else
			result = char_join(result, str[st.i++]);
	}
	return (result);
}

void	remove_empty_args(t_cmd *cmd)
{
	int	i;
	int	j;

	if (!cmd || !cmd->argv)
		return ;
	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		if (cmd->argv[i][0] != '\0' || (cmd->quoted && cmd->quoted[i]))
		{
			cmd->argv[j] = cmd->argv[i];
			if (cmd->quoted)
				cmd->quoted[j] = cmd->quoted[i];
			j++;
		}
		else
			free(cmd->argv[i]);
		i++;
	}
	cmd->argv[j] = NULL;
}

void	expand_cmd(t_cmd *cmd, t_shell *shell)
{
	int		i;
	char	*tmp;
	char	*expanded;

	while (cmd)
	{
		i = 0;
		while (cmd->argv && cmd->argv[i])
		{
			expanded = expand_var(cmd->argv[i], shell);
			if (!expanded)
				return ;
			free(cmd->argv[i]);
			cmd->argv[i] = expanded;
			tmp = remove_quotes(cmd->argv[i]);
			free(cmd->argv[i]);
			cmd->argv[i] = tmp;
			i++;
		}
		remove_empty_args(cmd);
		cmd = cmd->next;
	}
}

char	*remove_quotes(char *str)
{
	int		i;
	int		j;
	char	*res;
	char	quote;

	i = 0;
	j = 0;
	quote = 0;
	res = malloc(ft_strlen(str) + 1);
	if (!res)
		return (NULL);
	while (str[i])
	{
		if ((str[i] == '\'' || str[i] == '"') && quote == 0)
			quote = str[i++];
		else if (str[i] == quote)
		{
			quote = 0;
			i++;
		}
		else
			res[j++] = str[i++];
	}
	res[j] = '\0';
	return (res);
}
