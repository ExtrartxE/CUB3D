/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_int_to_hex.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 18:38:40 by praucq            #+#    #+#             */
/*   Updated: 2025/02/11 12:58:42 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_int_to_hex(unsigned int val, int maj)
{
	unsigned int	temp_div;
	unsigned int	temp_mod;
	char			c;
	int				r;
	int				writer;

	r = 0;
	writer = 0;
	temp_div = val / 16;
	temp_mod = val % 16;
	if (temp_div != 0)
		r = ft_print_int_to_hex(temp_div, maj);
	if (temp_mod < 10 && r >= 0)
	{
		c = 48 + temp_mod;
		writer = (int)write(1, &c, 1);
	}
	else if (temp_mod > 9 && r >= 0)
	{
		c = 87 + temp_mod - maj * 32;
		writer = (int)write(1, &c, 1);
	}
	if (writer < 0 || r < 0)
		return (-1);
	return (r + writer);
}
