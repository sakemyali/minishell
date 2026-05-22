/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_join.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:05 by yarikawa          #+#    #+#             */
/*   Updated: 2026/04/27 20:00:09 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*char_join(char *s, char c)
{
	char	tmp[2];
	char	*res;

	tmp[0] = c;
	tmp[1] = '\0';
	res = ft_strjoin(s, tmp);
	free(s);
	return (res);
}
