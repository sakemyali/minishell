/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_loop.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:47 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/09 13:50:22 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	minishell_loop(t_shell *shell)
{
	char	*line;

	while (!shell->should_exit)
	{
		line = read_input();
		if (g_signal == SIGINT)
		{
			shell->last_status = 130;
			g_signal = 0;
		}
		if (!line)
		{
			printf("exit\n");
			shell->should_exit = 1;
		}
		else
		{
			process_line(line, shell);
			free(line);
		}
	}
}
