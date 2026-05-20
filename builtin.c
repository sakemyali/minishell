/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:02 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/10 20:04:37 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strcmp(cmd, "echo"))
		return (1);
	if (!ft_strcmp(cmd, "cd"))
		return (1);
	if (!ft_strcmp(cmd, "pwd"))
		return (1);
	if (!ft_strcmp(cmd, "export"))
		return (1);
	if (!ft_strcmp(cmd, "unset"))
		return (1);
	if (!ft_strcmp(cmd, "env"))
		return (1);
	if (!ft_strcmp(cmd, "exit"))
		return (1);
	return (0);
}

int	exec_builtin(t_cmd *cmd, t_shell *shell)
{
	if (!cmd || !cmd->argv || !cmd->argv[0])
		return (1);
	if (!ft_strcmp(cmd->argv[0], "echo"))
		return (builtin_echo(cmd, shell));
	if (!ft_strcmp(cmd->argv[0], "cd"))
		return (builtin_cd(cmd, shell));
	if (!ft_strcmp(cmd->argv[0], "pwd"))
		return (builtin_pwd(cmd, shell));
	if (!ft_strcmp(cmd->argv[0], "export"))
		return (builtin_export(cmd, shell));
	if (!ft_strcmp(cmd->argv[0], "unset"))
		return (builtin_unset(cmd, shell));
	if (!ft_strcmp(cmd->argv[0], "env"))
		return (builtin_env(cmd, shell));
	if (!ft_strcmp(cmd->argv[0], "exit"))
		return (builtin_exit(cmd, shell));
	return (0);
}
