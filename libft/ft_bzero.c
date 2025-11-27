/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 12:19:45 by praucq            #+#    #+#             */
/*   Updated: 2024/10/18 18:16:12 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *mem, size_t n)
{
	size_t			i;
	unsigned char	*cmem;

	i = 0;
	cmem = (unsigned char *)mem;
	while (i < n)
	{
		cmem[i] = 0;
		i++;
	}
}
