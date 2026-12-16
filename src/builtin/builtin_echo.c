/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:20:15 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/07 23:56:38 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_n_option(char **argv, int *i)
{
	int	j;
	int	newline;

	newline = 1;
	while (argv[*i] && argv[*i][0] == '-' && argv[*i][1] == 'n')
	{
		j = 1;
		while (argv[*i][j] == 'n')
			j++;
		if (argv[*i][j] != '\0')
			break ;
		newline = 0;
		(*i)++;
	}
	return (newline);
}

static void	print_args(char **argv, int i)
{
	while (argv[i])
	{
		write(1, argv[i], ft_strlen(argv[i]));
		if (argv[i + 1])
			write(1, " ", 1);
		i++;
	}
}

int	builtin_echo(t_cmd *cmd, t_shell *shell)
{
	int	i;
	int	newline;

	(void)shell;
	i = 1;
	newline = parse_n_option(cmd->argv, &i);
	print_args(cmd->argv, i);
	if (newline)
		write(1, "\n", 1);
	return (0);
}
