/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:19:52 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/30 17:43:09 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*cd_get_path(t_cmd *cmd, t_shell *shell)
{
	char	*path;

	if (!cmd->argv[1])
	{
		path = env_get(shell->env, "HOME");
		if (!path || path[0] == '\0')
		{
			write(2, "cd: HOME not set\n", 17);
			return (NULL);
		}
	}
	else if (ft_strcmp(cmd->argv[1], "-") == 0)
	{
		path = env_get(shell->env, "OLDPWD");
		if (!path || path[0] == '\0')
		{
			write(2, "cd: OLDPWD not set\n", 19);
			return (NULL);
		}
		printf("%s\n", path);
	}
	else
		path = cmd->argv[1];
	return (path);
}

int	builtin_cd(t_cmd *cmd, t_shell *shell)
{
	char	oldpwd[4096];
	char	cwd[4096];
	char	*path;

	if (cmd->argv[1] && cmd->argv[2])
		return (write(2, "cd: too many arguments\n", 23), 1);
	if (!getcwd(oldpwd, sizeof(oldpwd)))
		oldpwd[0] = '\0';
	path = cd_get_path(cmd, shell);
	if (!path)
		return (1);
	if (chdir(path) != 0)
	{
		perror("cd");
		return (1);
	}
	if (getcwd(cwd, sizeof(cwd)))
	{
		env_set(&shell->env, "PWD", cwd);
		env_set(&shell->env, "OLDPWD", oldpwd);
	}
	return (0);
}
