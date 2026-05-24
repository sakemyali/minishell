/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_heredocs.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:22:01 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 15:56:53 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	run_heredoc(t_redir *redir, int fd, int *status)
{
	pid_t	pid;

	set_signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid < 0)
	{
		set_signal(SIGINT, sigint_prompt);
		return (1);
	}
	if (pid == 0)
	{
		set_signal(SIGINT, heredoc_sigint);
		set_signal(SIGQUIT, SIG_IGN);
		heredoc_child(redir->file, fd);
	}
	close(fd);
	waitpid(pid, status, 0);
	set_signal(SIGINT, sigint_prompt);
	return (0);
}

static int	check_heredoc_status(int status, t_shell *shell)
{
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		shell->last_status = 130;
		return (1);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
	{
		shell->last_status = 130;
		return (1);
	}
	return (0);
}

static int	process_one_heredoc(t_redir *r, t_shell *shell)
{
	int	fd;
	int	status;

	fd = open_heredoc_file();
	if (fd < 0)
		return (1);
	if (run_heredoc(r, fd, &status))
		return (1);
	if (check_heredoc_status(status, shell))
		return (1);
	fd = open("/tmp/.heredoc", O_RDONLY);
	if (fd < 0)
		return (1);
	r->heredoc_fd = fd;
	r->type = T_REDIR_IN;
	return (0);
}

int	process_heredocs(t_cmd *cmds, t_shell *shell)
{
	t_redir	*r;

	while (cmds)
	{
		r = cmds->redir;
		while (r)
		{
			if (r->type == T_HEREDOC)
			{
				if (process_one_heredoc(r, shell))
					return (1);
			}
			r = r->next;
		}
		cmds = cmds->next;
	}
	return (0);
}
