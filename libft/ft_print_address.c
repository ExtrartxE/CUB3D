/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_address.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 17:45:04 by praucq            #+#    #+#             */
/*   Updated: 2025/02/11 12:58:55 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_address(char *str)
{
	int	r;
	int	i;

	i = 0;
	r = 0;
	while (str[i] && str[i] == '0')
		i++;
	r = r + write(1, &str[i], 16 - i);
	return (r);
}

char	*ft_address_to_char(char *str, unsigned long long val, int half)
{
	unsigned long long	mod;
	int					i;

	i = 7;
	while (i > -1)
	{
		mod = val % 16;
		if (mod < 10)
			str[8 * half + i] = 48 + mod;
		else
			str[8 * half + i] = 87 + mod;
		val = val / 16;
		i--;
	}
	return (str);
}

int	ft_print_adress(void *ptr)
{
	char	*str;
	int		r;

	if (!ptr)
		return ((int)write(1, "0x0", 3));
	str = malloc(17 * sizeof(char));
	if (!str)
		return (-1);
	str[16] = '\0';
	str = ft_address_to_char(str, (unsigned long long)ptr / 4294967296, 0);
	str = ft_address_to_char(str, (unsigned long)ptr, 1);
	r = (int)write(1, "0x", 2);
	if (r != -1)
		r = r + ft_print_address(str);
	free(str);
	return (r);
}
