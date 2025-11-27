/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 12:23:13 by praucq            #+#    #+#             */
/*   Updated: 2025/03/21 20:57:55 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_belong(const char c, const char *set)
{
	size_t	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

int	ft_atoi(const char *str)
{
	size_t	i;
	int		neg;
	size_t	val;

	i = 0;
	neg = 1;
	val = 0;
	while (ft_belong(str[i], " \t\v\f\r\n") && str[i])
		i++;
	if ((str[i] == 43 || str[i] == 45) && str[i])
	{
		if (str[i] == 45)
			neg = neg * -1;
		i++;
	}
	while (str[i] > 47 && str[i] < 58 && str[i])
	{
		if ((val >= 922337203685477580 && (size_t)str[i] - 48 > 7)
			|| val >= 922337203685477581)
			return (-1);
		val = val * 10;
		val = val + (size_t)str[i] - 48;
		i++;
	}
	return (val * neg);
}
