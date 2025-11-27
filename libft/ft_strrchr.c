/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:46:42 by praucq            #+#    #+#             */
/*   Updated: 2024/10/19 18:44:21 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *str, int c)
{
	size_t			read;
	unsigned char	cc;

	if (!str[0] && c)
		return (NULL);
	cc = (unsigned char)c;
	read = 0;
	while (str[read])
		read++;
	if (cc == '\0')
		return ((char *)&str[read]);
	while (read-- > 0)
	{
		if ((unsigned char)str[read] == cc)
			return ((char *)&str[read]);
	}
	return (NULL);
}
