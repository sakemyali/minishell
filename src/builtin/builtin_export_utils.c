/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:20:29 by yarikawa          #+#    #+#             */
/*   Updated: 2026/04/27 20:00:33 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_value(char *value)
{
	printf("=\"");
	while (*value)
	{
		if (ft_strchr("\"\\$`", *value))
			printf("\\");
		printf("%c", *value);
		value++;
	}
	printf("\"");
}

void	print_export(t_env *env)
{
	while (env)
	{
		printf("declare -x %s", env->key);
		if (env->value)
			print_value(env->value);
		printf("\n");
		env = env->next;
	}
}
