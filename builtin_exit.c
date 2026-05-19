/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:20:23 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/31 12:58:53 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_numeric(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	builtin_exit(t_cmd *cmd, t_shell *shell)
{
	int	status;

	if (cmd->argv[1] && !is_numeric(cmd->argv[1]))
	{
		write(2, "exit: numeric argument required\n", 32);
		shell->should_exit = 1;
		return (2);
	}
	if (cmd->argv[1])
		status = ft_atoi(cmd->argv[1]);
	else
		status = shell->last_status;
	shell->should_exit = 1;
	shell->last_status = status;
	return (status);
}
