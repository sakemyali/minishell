/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 09:54:14 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	if (!s)
		return ;
	i = 0;
	while (s[i])
	{
		write (fd, &s[i], 1);
		i++;
	}
}

// #include <stdio.h> //perror
// #include <fcntl.h> //open

// int main(void)
// {
// 	printf("standard output(ft_putstr_fd):\n");
// 	ft_putstr_fd("Hello,world!", 1);
// 	ft_putchar_fd('\n', 1);
// 	int fd;
// 	fd = open("test_putstr_fd.txt", O_WRONLY | O_CREAT |
// 				O_TRUNC, 0644);
// 	if(fd == -1)
// 	{
// 		perror("file open failure");
// 		return (1);
// 	}
// 	ft_putstr_fd("File output:\n",fd);
// 	close(fd);
// 	printf("Finish.Please confirmation test_putstr_txt.\n");
// 	return (0);
// }