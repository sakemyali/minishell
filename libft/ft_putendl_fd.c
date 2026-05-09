/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putendl_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 01:56:20 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putendl_fd(char *s, int fd)
{
	ft_putstr_fd(s, fd);
	ft_putchar_fd('\n', fd);
}

// #include <stdio.h> //perror
// #include <fcntl.h> //open

// int main(void)
// {
// 	printf("standard output(ft_putendl_fd):\n");
// 	ft_putendl_fd("Hello,world!", 1);
// 	int fd;
// 	fd = open("test_putendl_fd.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
// 	if(fd == -1)
// 	{
// 		perror("file open failure");
// 		return (1);
// 	}
// 	ft_putendl_fd("File output:\n",fd);
// 	close(fd);
// 	printf("Finish.Please confirmation test_putendl_fd.txt.\n");
// 	return (0);
// }