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

static int	parse_status(char *str, int *status)
{
	unsigned long	n;
	unsigned long	limit;
	int				i;

	i = (str[0] == '+' || str[0] == '-');
	limit = 9223372036854775807UL + (str[0] == '-');
	if (!str[i])
		return (0);
	n = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		if (n > (limit - (str[i] - '0')) / 10)
			return (0);
		n = n * 10 + (str[i++] - '0');
	}
	if (str[0] == '-')
		n = 0 - n;
	*status = (unsigned char)n;
	return (1);
}

int	builtin_exit(t_cmd *cmd, t_shell *shell)
{
	int	status;

	status = shell->last_status;
	if (cmd->argv[1] && !parse_status(cmd->argv[1], &status))
	{
		write(2, "exit: numeric argument required\n", 32);
		shell->should_exit = 1;
		return (2);
	}
	if (cmd->argv[1] && cmd->argv[2])
	{
		write(2, "exit: too many arguments\n", 25);
		if (shell->last_status && !shell->current_cmds->next)
			return (shell->last_status);
		return (1);
	}
	shell->should_exit = 1;
	shell->last_status = status;
	return (status);
}
