/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 17:08:37 by praucq            #+#    #+#             */
/*   Updated: 2025/02/11 12:58:49 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_char_case_bis(char c, va_list args)
{
	char	*str;

	if (c == 'u')
		return (ft_putunbr_fd(va_arg(args, unsigned int), 1));
	else if (c == 's')
	{
		str = va_arg(args, char *);
		if (!str)
			return (ft_printf("(null)"));
		return ((int)write(1, str, ft_strlen(str)));
	}
	return (write(1, &c, 1));
}

static int	ft_char_case(char c, va_list args)
{
	char	test;

	if (c == 'c')
	{
		test = (char)va_arg(args, int);
		return ((int)write(1, &test, 1));
	}
	if (c == 'p')
		return (ft_print_adress(va_arg(args, void *)));
	if (c == 'd')
		return (ft_putnbr_fd(va_arg(args, int), 1));
	if (c == 'i')
		return (ft_putnbr_fd(va_arg(args, int), 1));
	if (c == 'x')
		return (ft_print_int_to_hex(va_arg(args, int), 0));
	if (c == 'X')
		return (ft_print_int_to_hex(va_arg(args, int), 1));
	if (c == '%')
		return (ft_putchar_fd('%', 1));
	return (ft_char_case_bis(c, args));
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		ind;
	size_t	writer;
	int		r;

	if (!str)
		return (0);
	va_start(args, str);
	writer = 0;
	r = 0;
	while (str[writer])
	{
		if (str[writer] == '%')
			ind = ft_char_case(str[++writer], args);
		else
			ind = write(1, &str[writer], 1);
		if (ind < 0)
			return (-1);
		writer++;
		r = r + ind;
	}
	va_end(args);
	return (r);
}
