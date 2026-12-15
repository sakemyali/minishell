/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:39 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 20:33:04 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

int	ft_strcmp(char *s1, char *s2)
{
	while (*s1 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

void	sigint_prompt(int sig)
{
	(void)sig;
	g_signal = SIGINT;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	set_signal(SIGINT, sigint_prompt);
	set_signal(SIGQUIT, SIG_IGN);
	shell.env = init_env(envp);
	shell.last_status = 0;
	shell.should_exit = 0;
	shell.current_cmds = 0;
	if (isatty(STDIN_FILENO) && isatty(STDOUT_FILENO))
		print_banner();
	minishell_loop(&shell);
	free_env(shell.env);
	rl_clear_history();
	return (shell.last_status);
}
