/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_var_name.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:33 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/28 00:04:57 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_var_name(char *str, int *i)
{
	int	start;

	start = *i;
	if (ft_isdigit(str[*i]))
		return (ft_substr(str, (*i)++, 1));
	if (!(ft_isalpha(str[*i]) || str[*i] == '_'))
		return (ft_strdup(""));
	(*i)++;
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

char	*expand_heredoc_line(char *line, t_shell *shell)
{
	t_expand	st;
	char		*result;

	st.i = 0;
	st.quote = 0;
	result = ft_strdup("");
	while (result && line[st.i])
	{
		if (!handle_dollar(line, &st, shell, &result))
			result = char_join(result, line[st.i++]);
	}
	free(line);
	return (result);
}
