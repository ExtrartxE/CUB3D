/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:44:07 by praucq            #+#    #+#             */
/*   Updated: 2024/10/18 19:11:13 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *mem, int c, size_t len)
{
	size_t			i;
	unsigned char	*cmem;
	unsigned char	cc;

	cc = (unsigned char)c;
	cmem = (unsigned char *)mem;
	i = 0;
	while (i < len)
	{
		cmem[i] = cc;
		i++;
	}
	return (mem);
}
