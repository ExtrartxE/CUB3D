/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 15:11:57 by praucq            #+#    #+#             */
/*   Updated: 2024/10/19 15:24:32 by praucq           ###   ########.fr       */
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

char	*ft_strtrim(const char *s1, const char *set)
{
	char	*str;
	size_t	i;
	size_t	j;

	if (!s1)
		return (NULL);
	i = 0;
	while (s1[i] && ft_belong(s1[i], set))
		i++;
	if (!s1[i])
		return (ft_strdup(""));
	j = ft_strlen(s1) - 1;
	while (ft_belong(s1[j], set))
		j--;
	str = malloc((j - i + 2) * sizeof(char));
	if (!str)
		return (0);
	str[j - i + 1] = '\0';
	while (j - i + 1)
	{
		str[j - i] = s1[j];
		j--;
	}
	return (str);
}
