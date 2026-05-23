/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:22:04 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 16:34:01 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redir	*new_redir(int type, char *file)
{
	t_redir	*r;

	r = ft_calloc(1, sizeof(t_redir));
	if (!r)
		return (NULL);
	r->type = type;
	r->file = file;
	r->heredoc_fd = -1;
	return (r);
}

void	add_redir(t_cmd *cmd, t_redir *redir)
{
	t_redir	*tmp;

	if (!cmd->redir)
	{
		cmd->redir = redir;
		return ;
	}
	tmp = cmd->redir;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = redir;
}

void	handle_input_redir(t_redir *r)
{
	int	fd;

	if (r->heredoc_fd != -1)
		fd = r->heredoc_fd;
	else
		fd = open(r->file, O_RDONLY);
	if (fd < 0)
	{
		perror(r->file);
		exit(1);
	}
	if (dup2(fd, STDIN_FILENO) < 0)
	{
		perror("dup2");
		close(fd);
		exit(1);
	}
	close(fd);
}

void	handle_output_redir(t_redir *r)
{
	int	fd;

	if (r->type == T_REDIR_OUT)
		fd = open(r->file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	else
		fd = open(r->file, O_CREAT | O_WRONLY | O_APPEND, 0644);
	if (fd < 0)
	{
		perror(r->file);
		exit(1);
	}
	if (dup2(fd, STDOUT_FILENO) < 0)
	{
		perror("dup2");
		close(fd);
		exit(1);
	}
	close(fd);
}

void	apply_redirections(t_cmd *cmd)
{
	t_redir	*r;

	r = cmd->redir;
	while (r)
	{
		if (r->type == T_REDIR_IN)
			handle_input_redir(r);
		else if (r->type == T_REDIR_OUT || r->type == T_APPEND)
			handle_output_redir(r);
		r = r->next;
	}
}
