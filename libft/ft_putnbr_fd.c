/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 18:24:47 by praucq            #+#    #+#             */
/*   Updated: 2025/02/11 12:58:53 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/* int	ft_putnbr_fd(int n, int fd)
{
	int	r;

	r = 0;
	if (n < 0)
	{
		r = r + ft_putchar_fd('-', fd);
		if (n == -2147483648)
		{
			r = r + ft_putchar_fd('2', fd);
			r = r + ft_putnbr_fd(147483648, fd);
		}
		else
			r = r + ft_putnbr_fd(-n, fd);
	}
	else
	{
		if (n < 10)
			r = r + ft_putchar_fd('0' + n, fd);
		else
		{
			r = r + ft_putnbr_fd(n / 10, fd);
			r = r + ft_putnbr_fd(n % 10, fd);
		}
	}
	return (r);
} */

int	ft_putnbr_fd(int n, int fd)
{
	int	r;

	r = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		r = ft_putchar_fd('-', fd);
		if (r < 0)
			return (-1);
		r = ft_putunbr_fd(-n, fd);
		if (r++ < 0)
			return (-1);
	}
	else
	{
		r = ft_putunbr_fd(n, fd);
		if (r < 0)
			return (-1);
	}
	return (r);
}

int	ft_putunbr_fd(unsigned int n, int fd)
{
	int	r;
	int	writer;

	r = 0;
	if (n < 10)
	{
		writer = ft_putchar_fd('0' + n, fd);
		if (writer < 0)
			return (-1);
		r = r + writer;
	}
	else
	{
		writer = ft_putunbr_fd(n / 10, fd);
		if (writer < 0)
			return (-1);
		r = r + writer;
		writer = ft_putunbr_fd(n % 10, fd);
		if (writer < 0)
			return (-1);
		r = r + writer;
	}
	return (r);
}
