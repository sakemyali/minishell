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

static char	*skip_space(char *s)
{
	while (*s == ' ' || (*s >= '\t' && *s <= '\r'))
		s++;
	return (s);
}

static int	parse_status(char *str, int *status)
{
	unsigned long	n;
	unsigned long	limit;
	int				i;

	str = skip_space(str);
	i = (str[0] == '+' || str[0] == '-');
	limit = 9223372036854775807UL + (str[0] == '-');
	if (!ft_isdigit(str[i]))
		return (0);
	n = 0;
	while (ft_isdigit(str[i]))
	{
		if (n > (limit - (str[i] - '0')) / 10)
			return (0);
		n = n * 10 + (str[i++] - '0');
	}
	if (*skip_space(str + i))
		return (0);
	if (str[0] == '-')
		n = 0 - n;
	*status = (unsigned char)n;
	return (1);
}

int	builtin_exit(t_cmd *cmd, t_shell *shell)
{
	int		status;
	char	**args;

	status = shell->last_status;
	args = cmd->argv + 1;
	if (args[0] && !ft_strcmp(args[0], "--"))
		args++;
	if (args[0] && !parse_status(args[0], &status))
	{
		write(2, "exit: numeric argument required\n", 32);
		shell->should_exit = 1;
		return (2);
	}
	if (args[0] && args[1])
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
