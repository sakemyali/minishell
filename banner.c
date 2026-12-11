/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   banner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:09:40 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/11 15:09:40 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static const char	*banner_left(int i)
{
	if (i == 0)
		return ("███╗   ███╗██╗███╗   ██╗██╗███████╗██");
	if (i == 1)
		return ("████╗ ████║██║████╗  ██║██║██╔════╝██");
	if (i == 2)
		return ("██╔████╔██║██║██╔██╗ ██║██║███████╗██");
	if (i == 3)
		return ("██║╚██╔╝██║██║██║╚██╗██║██║╚════██║██");
	if (i == 4)
		return ("██║ ╚═╝ ██║██║██║ ╚████║██║███████║██");
	return ("╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═");
}

static const char	*banner_right(int i)
{
	if (i == 0)
		return ("╗  ██╗███████╗██╗     ██╗");
	if (i == 1)
		return ("║  ██║██╔════╝██║     ██║");
	if (i == 2)
		return ("█████║█████╗  ██║     ██║");
	if (i == 3)
		return ("╔══██║██╔══╝  ██║     ██║");
	if (i == 4)
		return ("║  ██║███████╗███████╗███████╗");
	return ("╝  ╚═╝╚══════╝╚══════╝╚══════╝");
}

static void	type_text(const char *s, int delay)
{
	size_t			len;
	volatile int	wait;

	while (*s)
	{
		len = 1;
		while ((s[len] & 0xC0) == 0x80)
			len++;
		write(STDOUT_FILENO, s, len);
		s += len;
		wait = 0;
		while (wait < delay)
			wait++;
	}
}

static void	type_row(int i)
{
	const char	*colors;

	colors = "218212206170134098";
	write(STDOUT_FILENO, "  \033[1;38;5;", 11);
	write(STDOUT_FILENO, colors + i * 3, 3);
	write(STDOUT_FILENO, "m", 1);
	type_text(banner_left(i), 2500000);
	type_text(banner_right(i), 2500000);
	write(STDOUT_FILENO, "\033[0m\n", 5);
}

void	print_banner(void)
{
	int	i;

	write(STDOUT_FILENO, "\n", 1);
	i = 0;
	while (i < 6)
	{
		type_row(i);
		i++;
	}
	write(STDOUT_FILENO, "\n  \033[2;37m", 10);
	type_text("a bash-like shell in C · pipes, redirections, here-docs, $VAR",
		10000000);
	write(STDOUT_FILENO, "\033[0m\n\n  \033[38;5;212m●\033[0m ", 27);
	write(STDOUT_FILENO, "\033[2;37mtype ", 12);
	write(STDOUT_FILENO, "\033[0;1mexit\033[0;2;37m or press ", 29);
	write(STDOUT_FILENO, "\033[0;1mCtrl-D\033[0;2;37m to leave\033[0m\n\n", 36);
}
