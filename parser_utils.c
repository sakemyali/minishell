/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:55 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 18:03:34 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = ft_calloc(1, sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	return (cmd);
}

void	add_cmd(t_cmd **list, t_cmd *new)
{
	t_cmd	*tmp;

	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

int	add_arg(t_cmd *cmd, char *value)
{
	char	**new_argv;
	int		i;

	i = 0;
	while (cmd->argv && cmd->argv[i])
		i++;
	new_argv = ft_calloc(i + 2, sizeof(char *));
	if (!new_argv)
		return (0);
	i = 0;
	while (cmd->argv && cmd->argv[i])
	{
		new_argv[i] = ft_strdup(cmd->argv[i]);
		if (!new_argv[i])
			return (free_split(new_argv), 0);
		i++;
	}
	new_argv[i] = ft_strdup(value);
	if (!new_argv[i])
		return (free_split(new_argv), 0);
	free_split(cmd->argv);
	cmd->argv = new_argv;
	return (1);
}
