/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_cmd_path.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:30 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/27 22:51:21 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static int	is_runnable(char *path)
{
	int	fd;

	fd = open(path, O_RDONLY | O_DIRECTORY);
	if (fd >= 0)
		return (close(fd), 0);
	if (access(path, X_OK) == 0)
		return (1);
	return (2 * (access(path, F_OK) == 0));
}

static char	*search_path(char **paths, char *cmd)
{
	char	*tmp;
	char	*full;
	char	*denied;
	int		i;
	int		r;

	i = 0;
	denied = NULL;
	while (paths[i++])
	{
		tmp = ft_strjoin(paths[i - 1], "/");
		full = ft_strjoin(tmp, cmd);
		free(tmp);
		r = is_runnable(full);
		if (r == 1)
			return (free(denied), full);
		if (r == 2 && !denied)
			denied = full;
		else
			free(full);
	}
	return (denied);
}

char	*get_cmd_path(char *cmd, t_env *env)
{
	char	**paths;
	char	*path_env;
	char	*full;

	if (!cmd[0])
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path_env = env_get(env, "PATH");
	if (!path_env)
		return (ft_strdup(cmd));
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	full = search_path(paths, cmd);
	free_split(paths);
	return (full);
}
