/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:20:33 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/08 00:03:45 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_export(t_cmd *cmd, t_shell *shell)
{
	int	i;
	int	status;

	i = 0;
	if (!cmd->argv[1])
	{
		print_export(shell->env);
		return (0);
	}
	i = 1;
	status = 0;
	while (cmd->argv[i])
	{
		if (export_var(shell, cmd->argv[i]))
			status = 1;
		i++;
	}
	return (status);
}
