/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_loop_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:47 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 00:33:02 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*read_input(void)
{
	char	*line;

	line = readline("minishell$ ");
	if (line && *line)
		add_history(line);
	return (line);
}

int	handle_heredoc(t_cmd *cmds, t_token *tokens, t_shell *shell)
{
	if (process_heredocs(cmds, shell))
	{
		free_cmds(cmds);
		free_tokens(tokens);
		shell->current_cmds = NULL;
		return (1);
	}
	return (0);
}

int	process_line(char *line, t_shell *shell)
{
	t_token	*tokens;
	t_cmd	*cmds;

	tokens = tokenize(line);
	if (!tokens)
		return (1);
	cmds = parse_pipeline(tokens, shell);
	if (!cmds)
	{
		free_tokens(tokens);
		return (1);
	}
	shell->current_cmds = cmds;
	expand_cmd(cmds, shell);
	if (handle_heredoc(cmds, tokens, shell))
		return (1);
	execute_pipeline(cmds, shell);
	free_cmds(cmds);
	free_tokens(tokens);
	shell->current_cmds = NULL;
	return (1);
}
