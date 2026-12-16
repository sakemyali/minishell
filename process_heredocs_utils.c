/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_heredocs_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:22:01 by yarikawa          #+#    #+#             */
/*   Updated: 2026/04/29 11:18:39 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	heredoc_sigint(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	exit(130);
}

int	heredoc_child(t_redir *r, int fd, t_shell *shell)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (!ft_strcmp(line, r->file))
		{
			free(line);
			break ;
		}
		if (!r->quoted)
			line = expand_heredoc_line(line, shell);
		if (!line)
			break ;
		write (fd, line, ft_strlen(line));
		write (fd, "\n", 1);
		free (line);
	}
	close(fd);
	exit(0);
}

static int	try_open(int i, int *rfd)
{
	char	*num;
	char	*name;
	int		fd;

	num = ft_itoa(i);
	if (!num)
		return (-1);
	name = ft_strjoin("/tmp/.heredoc", num);
	free(num);
	if (!name)
		return (-1);
	fd = open(name, O_CREAT | O_EXCL | O_WRONLY, 0600);
	if (fd >= 0)
	{
		*rfd = open(name, O_RDONLY);
		unlink(name);
		if (*rfd < 0)
			close(fd);
		if (*rfd < 0)
			fd = -1;
	}
	free(name);
	return (fd);
}

int	open_heredoc_file(int *rfd)
{
	int	fd;
	int	i;

	i = 0;
	fd = -1;
	errno = EEXIST;
	while (fd < 0 && errno == EEXIST && i < 1000)
		fd = try_open(i++, rfd);
	return (fd);
}

char	*remove_quotes(char *str)
{
	int		i;
	int		j;
	char	*res;
	char	quote;

	i = 0;
	j = 0;
	quote = 0;
	res = malloc(ft_strlen(str) + 1);
	if (!res)
		return (NULL);
	while (str[i])
	{
		if ((str[i] == '\'' || str[i] == '"') && quote == 0)
			quote = str[i++];
		else if (str[i] == quote)
		{
			quote = 0;
			i++;
		}
		else
			res[j++] = str[i++];
	}
	res[j] = '\0';
	return (res);
}
