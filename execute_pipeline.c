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

int	has_redir(t_cmd *cmd)
{
	return (cmd->redir != NULL);
}

void	execute_pipeline(t_cmd *cmds, t_shell *shell)
{
	if (!cmds)
		return ;
	if (!cmds->next && cmds->argv && is_builtin(cmds->argv[0])
		&& !has_redir(cmds))
		shell->last_status = exec_builtin(cmds, shell);
	else
		exec_pipeline_fork(cmds, shell);
}
