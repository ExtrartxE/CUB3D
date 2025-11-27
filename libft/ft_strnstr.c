/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:47:06 by praucq            #+#    #+#             */
/*   Updated: 2024/10/19 18:09:16 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t size)
{
	size_t	read0;
	size_t	readn;
	size_t	lenn;

	if (!needle[0])
		return ((char *)haystack);
	if (!haystack[0])
		return (NULL);
	lenn = ft_strlen(needle);
	if (size < lenn)
		return (NULL);
	read0 = 0;
	while (haystack[read0] && read0 < size - lenn + 1)
	{
		readn = 0;
		while (haystack[read0 + readn] == needle[readn] && readn < lenn)
			readn++;
		if (readn == lenn)
			return ((char *)&haystack[read0]);
		read0++;
	}
	return (NULL);
}
