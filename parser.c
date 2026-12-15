/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:58 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/31 13:05:52 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_redir(int type)
{
	return (type == T_REDIR_IN || type == T_REDIR_OUT
		|| type == T_APPEND || type == T_HEREDOC);
}

int	handle_redir(t_token **tok, t_cmd *cmd)
{
	t_redir	*r;
	int		type;
	char	*file;

	type = (*tok)->type;
	*tok = (*tok)->next;
	if (!*tok || (*tok)->type != T_WORD)
		return (1);
	file = ft_strdup((*tok)->value);
	if (!file)
		return (1);
	r = new_redir(type, file);
	if (!r)
	{
		free(file);
		return (1);
	}
	add_redir(cmd, r);
	*tok = (*tok)->next;
	return (0);
}

t_cmd	*parse_single_command(t_token **tok)
{
	t_cmd	*cmd;

	cmd = new_cmd();
	if (!cmd)
		return (NULL);
	while (*tok && (*tok)->type != T_PIPE)
	{
		if ((*tok)->type == T_WORD)
		{
			if (!add_arg(cmd, (*tok)->value))
				return (free_cmds(cmd), NULL);
			*tok = (*tok)->next;
		}
		else if (is_redir((*tok)->type))
		{
			if (handle_redir(tok, cmd))
				return (free_cmds(cmd), NULL);
			continue ;
		}
		else
			*tok = (*tok)->next;
	}
	if (!cmd->argv && !cmd->redir)
		return (free_cmds(cmd), NULL);
	return (cmd);
}

static t_cmd	*syntax_error(t_token *tok, t_shell *shell)
{
	char	*near;

	near = "newline";
	if (tok)
		near = tok->value;
	write(2, "minishell: syntax error near unexpected token `", 47);
	write(2, near, ft_strlen(near));
	write(2, "'\n", 2);
	shell->last_status = 2;
	return (NULL);
}

t_cmd	*parse_pipeline(t_token *tok, t_shell *shell)
{
	t_cmd	*cmd_list;
	t_cmd	*cmd;

	cmd_list = NULL;
	if (!tok || tok->type == T_PIPE)
		return (syntax_error(tok, shell));
	while (tok)
	{
		cmd = parse_single_command(&tok);
		if (!cmd)
			return (free_cmds(cmd_list), syntax_error(tok, shell));
		add_cmd(&cmd_list, cmd);
		if (tok && tok->type == T_PIPE)
		{
			tok = tok->next;
			if (!tok || tok->type == T_PIPE)
				return (free_cmds(cmd_list), syntax_error(tok, shell));
		}
	}
	return (cmd_list);
}
