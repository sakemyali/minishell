/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:20:54 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/30 17:01:07 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_pwd(t_cmd *cmd, t_shell *shell)
{
	char	buf[4096];

	(void)cmd;
	if (!getcwd(buf, sizeof(buf)))
	{
		perror("pwd");
		shell->last_status = 1;
		return (1);
	}
	printf("%s\n", buf);
	shell->last_status = 0;
	return (0);
}
