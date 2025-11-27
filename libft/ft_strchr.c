/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:46:24 by praucq            #+#    #+#             */
/*   Updated: 2024/10/19 18:41:00 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *str, int c)
{
	size_t	read;
	char	cc;

	cc = (char)c;
	read = 0;
	while (str[read])
	{
		if (str[read] == cc)
			return ((char *)&str[read]);
		read++;
	}
	if (cc == '\0')
		return ((char *)&str[read]);
	return (NULL);
}
