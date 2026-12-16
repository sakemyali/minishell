/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:13 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/09 11:59:56 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	run_builtin_here(t_cmd *cmd, t_shell *shell)
{
	int	saved_in;
	int	saved_out;
	int	status;

	if (!cmd->redir)
		return (exec_builtin(cmd, shell));
	saved_in = dup(STDIN_FILENO);
	saved_out = dup(STDOUT_FILENO);
	if (saved_in < 0 || saved_out < 0)
		return (perror("dup"), close(saved_in), close(saved_out), 1);
	status = 1;
	if (!apply_redirections(cmd))
		status = exec_builtin(cmd, shell);
	fflush(stdout);
	dup2(saved_in, STDIN_FILENO);
	dup2(saved_out, STDOUT_FILENO);
	close(saved_in);
	close(saved_out);
	return (status);
}

void	execute_pipeline(t_cmd *cmds, t_shell *shell)
{
	if (!cmds)
		return ;
	if (!cmds->next && cmds->argv && is_builtin(cmds->argv[0]))
		shell->last_status = run_builtin_here(cmds, shell);
	else
		exec_pipeline_fork(cmds, shell);
}
