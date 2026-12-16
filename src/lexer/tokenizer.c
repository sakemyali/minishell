/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:22:21 by yarikawa          #+#    #+#             */
/*   Updated: 2026/04/29 22:19:20 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*extract_word(char *input, int *i)
{
	int		start;
	char	quote;

	start = *i;
	quote = 0;
	while (input[*i])
	{
		if ((input[*i] == '\'' || input[*i] == '"') && quote == 0)
			quote = input[*i];
		else if (input[*i] == quote)
			quote = 0;
		else if (!quote && (is_space(input[*i]) || input[*i] == '|'
				|| input[*i] == '>' || input[*i] == '<'))
			break ;
		(*i)++;
	}
	return (ft_strndup(input + start, *i - start));
}

static int	add_opt(t_token **list, char *s, int type, int *i)
{
	char	*dup;
	t_token	*new;

	dup = ft_strdup(s);
	if (!dup)
		return (0);
	new = new_token(dup, type);
	if (!new)
	{
		free(dup);
		return (0);
	}
	add_token(list, new);
	if (s[1])
		*i += 2;
	else
		(*i)++;
	return (1);
}

int	handle_operator(char *input, int *i, t_token **list)
{
	if (input[*i] == '>')
	{
		if (input[*i + 1] && input[*i + 1] == '>')
			add_opt(list, ">>", T_APPEND, i);
		else
			add_opt(list, ">", T_REDIR_OUT, i);
		return (1);
	}
	if (input[*i] == '<')
	{
		if (input[*i + 1] && input[*i + 1] == '<')
			add_opt(list, "<<", T_HEREDOC, i);
		else
			add_opt(list, "<", T_REDIR_IN, i);
		return (1);
	}
	if (input[*i] == '|')
	{
		add_opt(list, "|", T_PIPE, i);
		return (1);
	}
	return (0);
}

void	tokenize_word(char *input, int *i, t_token **list)
{
	t_token	*new;
	char	*word;

	word = extract_word(input, i);
	if (!word)
		return ;
	new = new_token(word, T_WORD);
	if (!new)
	{
		free(word);
		return ;
	}
	add_token(list, new);
}

t_token	*tokenize(char *input)
{
	t_token	*list;
	int		i;

	list = NULL;
	i = 0;
	while (input[i])
	{
		if (is_space(input[i]))
			i++;
		else if (handle_operator(input, &i, &list))
			;
		else
			tokenize_word(input, &i, &list);
	}
	return (list);
}
