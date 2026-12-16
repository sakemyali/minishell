/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:13 by yarikawa          #+#    #+#             */
/*   Updated: 2026/04/29 09:34:15 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_heredocs(t_redir *r)
{
	while (r)
	{
		if (r->heredoc_fd != -1)
		{
			close(r->heredoc_fd);
			r->heredoc_fd = -1;
		}
		r = r->next;
	}
}

void	update_fds(int *in_fd, int *pipe_fd, t_cmd *cur)
{
	if (*in_fd != STDIN_FILENO)
		close(*in_fd);
	if (cur->next)
	{
		close(pipe_fd[1]);
		*in_fd = pipe_fd[0];
	}
}
