/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 12:24:17 by praucq            #+#    #+#             */
/*   Updated: 2024/10/19 14:26:35 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t count, size_t size)
{
	void	*mem;
	size_t	tmp;

	if (!count || !size)
		return (malloc(0));
	tmp = count * size;
	if (tmp / count != size)
		return (NULL);
	mem = malloc(tmp);
	if (!mem)
		return (NULL);
	ft_bzero(mem, tmp);
	return (mem);
}
