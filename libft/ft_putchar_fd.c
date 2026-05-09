/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 08:57:13 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

// #include <stdio.h>
// #include <fcntl.h> //open
// #include <unistd.h> //close,write

// int main(void)
// {
// 	//1.standard output
// 	printf("standard output(fd = 1):\n");
// 	ft_putchar_fd('A', 1);
// 	ft_putchar_fd('\n', 1);
// 	//2.file output test
// 	int fd;
// 	fd = open("test_putchar.txt",O_WRONLY | O_CREAT |
// 				O_TRUNC, 0644); //0644=rw-r--r--
// 	if(fd == -1)
// 	{
// 		perror("file open failure.");
// 		return (1);
// 	}
// 	printf("file test_putchar.txt now output...\n");
// 	ft_putchar_fd('X', fd);
// 	ft_putchar_fd('Y', fd);
// 	ft_putchar_fd('Z', fd);
// 	ft_putchar_fd('\n', fd);
// 	close(fd);
// 	printf("finish.Please confirmation test_putchar.txt.\n");
// 	return (0);
// }