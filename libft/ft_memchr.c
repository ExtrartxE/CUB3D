/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:45:11 by praucq            #+#    #+#             */
/*   Updated: 2025/02/11 12:58:51 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(void *str, int c, size_t n)
{
	size_t			i;
	unsigned char	*cstr;
	unsigned char	cc;

	cc = (unsigned char)c;
	cstr = (unsigned char *)str;
	i = 0;
	while (i < n)
	{
		if (cstr[i] == cc)
			return (str);
		str++;
		i++;
	}
	return (0);
}
