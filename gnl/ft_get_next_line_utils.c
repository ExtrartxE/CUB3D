/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_next_line_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 14:32:34 by praucq            #+#    #+#             */
/*   Updated: 2025/10/30 11:02:53 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_get_next_line.h"

size_t	ft_strlen_from_gnl(char *str)
{
	size_t		i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_bzero_from_gnl(void *mem, size_t n)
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

void	*ft_calloc_from_gnl(size_t count, size_t size)
{
	void	*mem;
	size_t	tmp;

	if (!count || !size)
		return (NULL);
	tmp = count * size;
	if (tmp / count != size)
		return (NULL);
	mem = malloc(tmp);
	if (!mem)
		return (NULL);
	ft_bzero_from_gnl(mem, tmp);
	return (mem);
}

char	*ft_strchr_from_gnl(const char *str, int c)
{
	size_t	read;
	char	cc;

	if (!str)
		return (NULL);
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

char	*ft_strjoin_from_gnl(char *s1, char *s2)
{
	char	*str;
	int		i;
	int		j;
	int		size;

	if (!s1 || !s2)
		return (NULL);
	size = ft_strlen_from_gnl(s1);
	str = malloc ((size + ft_strlen_from_gnl(s2) + 1) * sizeof(char));
	if (!str)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		str[i + j] = s2[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}
