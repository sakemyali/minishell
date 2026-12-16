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
		if (handle_quote(str, &st.i, &st.quote))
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

static int	mark_quoted(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->argv && cmd->argv[i])
		i++;
	cmd->quoted = ft_calloc(i + 1, sizeof(int));
	if (!cmd->quoted)
		return (1);
	i = 0;
	while (cmd->argv && cmd->argv[i])
	{
		cmd->quoted[i] = (ft_strchr(cmd->argv[i], '\'') != NULL
				|| ft_strchr(cmd->argv[i], '"') != NULL);
		i++;
	}
	return (0);
}

static int	expand_redirs(t_redir *r, t_shell *shell)
{
	char	*done;

	while (r)
	{
		if (r->type == T_HEREDOC)
			r->quoted = ft_strchr(r->file, '\'') || ft_strchr(r->file, '"');
		if (r->type == T_HEREDOC)
			done = remove_quotes(r->file);
		else
			done = expand_var(r->file, shell);
		if (!done)
			return (1);
		free(r->file);
		r->file = done;
		r = r->next;
	}
	return (0);
}

void	expand_cmd(t_cmd *cmd, t_shell *shell)
{
	int		i;
	char	*expanded;

	while (cmd)
	{
		if (mark_quoted(cmd) || expand_redirs(cmd->redir, shell))
			return ;
		i = 0;
		while (cmd->argv && cmd->argv[i])
		{
			expanded = expand_var(cmd->argv[i], shell);
			if (!expanded)
				return ;
			free(cmd->argv[i]);
			cmd->argv[i] = expanded;
			i++;
		}
		remove_empty_args(cmd);
		cmd = cmd->next;
	}
}
