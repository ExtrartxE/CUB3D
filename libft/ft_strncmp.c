/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 12:10:04 by praucq            #+#    #+#             */
/*   Updated: 2024/10/19 13:20:52 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	l1;
	size_t	l2;
	int		diff;
	size_t	i;

	l1 = ft_strlen(s1);
	l2 = ft_strlen(s2);
	diff = 0;
	i = 0;
	while (i <= l1 && i <= l2 && i < n)
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
		{
			diff = (unsigned char)s1[i] - (unsigned char)s2[i];
			i = l1;
		}
		i++;
	}
	return (diff);
}
