/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 15:04:26 by praucq            #+#    #+#             */
/*   Updated: 2024/10/18 20:08:36 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(const char *s1, const char *s2)
{
	size_t	ls1;
	size_t	ls2;
	size_t	i;
	char	*str;

	if (!s1 && !s2)
		return (ft_strdup(""));
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	ls1 = ft_strlen(s1);
	ls2 = ft_strlen(s2);
	str = malloc((ls1 + ls2 + 1) * sizeof(char));
	if (!str)
		return (NULL);
	i = -1;
	while (++i < ls1)
		str[i] = s1[i];
	i = -1;
	while (++i < ls2)
		str[ls1 + i] = s2[i];
	str[ls1 + ls2] = '\0';
	return (str);
}
