/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 17:12:35 by praucq            #+#    #+#             */
/*   Updated: 2025/02/11 12:58:55 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdarg.h>

int		ft_printf(const char *str, ...);

int		ft_print_int_to_hex(unsigned int val, int maj);

int		ft_print_adress(void *addr);

int		ft_putnbr_fd(int n, int fd);

int		ft_putunbr_fd(unsigned int n, int fd);

int		ft_putchar_fd(char c, int fd);

#endif
