/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:13 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/09 14:57:22 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_status(int status, t_shell *shell)
{
	int	sig;

	if (WIFEXITED(status))
		shell->last_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		shell->last_status = 128 + sig;
		if (sig == SIGINT)
			write(1, "\n", 1);
		else if (sig == SIGQUIT)
		{
			write(1, "\n", 1);
			write(1, "Quit (core dumped)\n", 19);
		}
	}
}

void	wait_pipeline(pid_t last_pid, t_shell *shell)
{
	pid_t	wpid;
	int		status;

	wpid = wait(&status);
	while (wpid > 0)
	{
		if (wpid == last_pid)
			update_status(status, shell);
		wpid = wait(&status);
	}
}

pid_t	run_pipeline(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*cur;
	int		in_fd;
	int		pipe_fd[2];
	pid_t	pid;
	pid_t	last_pid;

	in_fd = STDIN_FILENO;
	cur = cmds;
	while (cur)
	{
		if (cur->next && pipe(pipe_fd) == -1)
			return (-1);
		pid = fork();
		if (pid == 0)
		{
			setup_child_signals();
			exec_child_process(cur, in_fd, pipe_fd, shell);
		}
		last_pid = pid;
		update_fds(&in_fd, pipe_fd, cur);
		cur = cur->next;
	}
	return (last_pid);
}

void	exec_pipeline_fork(t_cmd *cmds, t_shell *shell)
{
	pid_t	last_pid;

	setup_execution_signals();
	last_pid = run_pipeline(cmds, shell);
	wait_pipeline(last_pid, shell);
	setup_prompt_signals();
}
