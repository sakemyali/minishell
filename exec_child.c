/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_child.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:13 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/29 21:06:26 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	setup_child_io(t_cmd *cmd, int in_fd, int *pipe_fd)
{
	if (in_fd != STDIN_FILENO)
	{
		dup2(in_fd, STDIN_FILENO);
		close(in_fd);
	}
	if (pipe_fd)
	{
		dup2(pipe_fd[1], STDOUT_FILENO);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
	}
	if (apply_redirections(cmd))
		exit(1);
}

static void	exec_error(char *path, char **envp, char *cmd_name)
{
	int	err;

	err = errno;
	if (err == ENOENT)
	{
		write(2, cmd_name, ft_strlen(cmd_name));
		write(2, ": No such file or directory\n", 28);
		free(path);
		free_split(envp);
		exit(127);
	}
	perror(cmd_name);
	free(path);
	free_split(envp);
	if (err == EACCES || err == EISDIR)
		exit(126);
	exit(1);
}

static void	execute_command(t_cmd *cmd, t_shell *shell)
{
	char	*path;
	char	**envp;

	if (!cmd || !cmd->argv || !cmd->argv[0])
		exit(0);
	if (is_builtin(cmd->argv[0]))
		exit(exec_builtin(cmd, shell));
	envp = env_to_array(shell->env);
	if (!envp)
		exit(1);
	path = get_cmd_path(cmd->argv[0], shell->env);
	if (!path)
	{
		write(2, cmd->argv[0], ft_strlen(cmd->argv[0]));
		write(2, ": command not found\n", 20);
		free_split(envp);
		exit(127);
	}
	execve(path, cmd->argv, envp);
	exec_error(path, envp, cmd->argv[0]);
}

static void	exec_child(t_cmd *cmd, int in_fd, int *pipe_fd, t_shell *shell)
{
	t_cmd	*other;

	other = shell->current_cmds;
	while (other)
	{
		if (other != cmd)
			close_heredocs(other->redir);
		other = other->next;
	}
	setup_child_io(cmd, in_fd, pipe_fd);
	execute_command(cmd, shell);
}

void	exec_child_process(t_cmd *cur, int in_fd, int *pipe_fd, t_shell *shell)
{
	if (!cur)
		exit(1);
	set_signal(SIGINT, SIG_DFL);
	set_signal(SIGQUIT, SIG_DFL);
	if (cur->next)
		exec_child(cur, in_fd, pipe_fd, shell);
	else
		exec_child(cur, in_fd, NULL, shell);
}
