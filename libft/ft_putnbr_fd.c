/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 10:26:51 by yarikawa          #+#    #+#             */
/*   Updated: 2025/05/17 01:55:06 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_fd(int n, int fd)
{
	char	c;

	if (n == -2147483648)
	{
		write(fd, "-2147483648", 11);
		return ;
	}
	if (n < 0)
	{
		write (fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
	{
		ft_putnbr_fd (n / 10, fd);
	}
	c = n % 10 + '0';
	write (fd, &c, 1);
}

// #include <stdio.h> //perror
// #include <fcntl.h> //open

// int main(void)
// {
// 	printf("standard output(ft_putnbr_fd):\n");
// 	ft_putnbr_fd(1234567890, 1);
// 	ft_putchar_fd('\n', 1);
// 	int fd;
// 	fd = open("test_putnbr_fd.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
// 	if(fd == -1)
// 	{
// 		perror("file open failure");
// 		return (1);
// 	}
// 	ft_putstr_fd("File output:\n",fd);
// 	close(fd);
// 	printf("Finish.Please confirmation text_putnbr_fd.txt.\n");
// 	return (0);
// }
