/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 15:25:46 by praucq            #+#    #+#             */
/*   Updated: 2025/03/20 18:58:35 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	**ft_freesplit(char **split)
{
	size_t	i;

	i = 0;
	if (split)
	{
		while (split[i] != NULL)
		{
			free(split[i]);
			i++;
		}
		free(split);
	}
	return (NULL);
}

static	int	ft_is_c(const char cs, const char c)
{
	if (cs == c)
		return (1);
	return (0);
}

static	int	get_nb_words(const char *str, const char c)
{
	int	ls;
	int	i;

	ls = 0;
	i = 0;
	while (str[i])
	{
		while (str[i] && ft_is_c(str[i], c))
			i++;
		if (str[i])
			ls++;
		while (str[i] && !ft_is_c(str[i], c))
			i++;
	}
	return (ls);
}

static	char	*get_word(char **split, int ind, char *str, char c)
{
	int	i;
	int	lw;

	lw = 0;
	i = 0;
	while (ft_is_c(str[i + lw], c) && str[i])
		i++;
	while (!ft_is_c(str[i + lw], c) && str[i + lw])
		lw++;
	if (!lw)
		return (ft_strdup(""));
	split[ind] = malloc(lw + 1);
	if (!split[ind])
	{
		free(split[ind]);
		return (NULL);
	}
	lw = 0;
	while (!ft_is_c(str[i + lw], c) && str[i + lw])
	{
		split[ind][lw] = str[i + lw];
		lw++;
	}
	split[ind][lw] = '\0';
	return (&str[i + lw]);
}

char	**ft_split(char *str, char c)
{
	char	**split;
	int		i;
	int		nb;

	if (!str)
		return (NULL);
	nb = get_nb_words(str, c);
	split = malloc((nb + 1) * sizeof(char *));
	if (!split)
		return (NULL);
	if (nb == 0)
	{
		split[0] = NULL;
		return (split);
	}
	i = 0;
	while (i < nb)
	{
		str = get_word(split, i, str, c);
		if (!str)
			return (ft_freesplit(split));
		i++;
	}
	split[i] = NULL;
	return (split);
}
