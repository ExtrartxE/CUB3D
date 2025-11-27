/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_next_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 14:31:53 by praucq            #+#    #+#             */
/*   Updated: 2025/10/22 16:57:58 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_get_next_line.h"

static	char	*ft_join_free(char **s1, char **s2)
{
	char	*ret;

	if (*s1)
		ret = ft_strjoin_from_gnl(*s1, *s2);
	else
		ret = ft_strjoin_from_gnl("", *s2);
	free(*s1);
	return (ret);
}

char	*ft_clean_buffer(char **buffer)
{
	int		i;
	int		j;
	char	*remain;

	i = 0;
	while ((*buffer)[i] && (*buffer)[i] != '\n')
		i++;
	if (!((*buffer)[i]))
		return (free(*buffer), *buffer = NULL, NULL);
	remain = ft_calloc_from_gnl((
				ft_strlen_from_gnl(*buffer) - i + 1), sizeof(char));
	if (!remain)
		return (free(*buffer), *buffer = NULL, NULL);
	i++;
	j = 0;
	while ((*buffer)[i])
	{
		remain[j] = (*buffer)[i];
		i++;
		j++;
	}
	return (free(*buffer), *buffer = NULL, remain);
}

static	char	*ft_get_line_content(char **buffer)
{
	int		i;
	int		len;
	char	*line;

	len = 0;
	if (!(*buffer) || !((*buffer)[len]))
		return (NULL);
	while ((*buffer)[len] && (*buffer)[len] != '\n')
		len++;
	if ((*buffer)[len] == '\n')
		len++;
	i = -1;
	line = ft_calloc_from_gnl((len + 1), sizeof(char));
	if (!line)
		return (free(*buffer), *buffer = NULL, NULL);
	while (++i < len)
		line[i] = (*buffer)[i];
	line[i] = '\0';
	return (line);
}

static	char	*ft_create_buffer(int fd, char **buffer)
{
	char	*buf;
	int		reader;

	buf = ft_calloc_from_gnl((BUFFER_SIZE + 1), sizeof(char));
	if (!buf)
		return (free(*buffer), *buffer = NULL, NULL);
	reader = 1;
	while (reader > 0)
	{
		reader = read(fd, buf, BUFFER_SIZE);
		if (reader == -1)
			return (free(buf), free(*buffer), *buffer = NULL, NULL);
		buf[reader] = '\0';
		*buffer = ft_join_free(buffer, &buf);
		if (ft_strchr_from_gnl(buf, '\n') || !(*buffer))
			reader = 0;
	}
	return (free(buf), *buffer);
}

char	*ft_get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0
		|| BUFFER_SIZE > 2147483647)
		return (NULL);
	if (!buffer)
		buffer = ft_calloc_from_gnl(1, 1);
	if (!buffer)
		return (NULL);
	buffer = ft_create_buffer(fd, &buffer);
	if (!buffer)
		return (NULL);
	line = ft_get_line_content(&buffer);
	if (!line)
		return (free(buffer), buffer = NULL, NULL);
	buffer = ft_clean_buffer(&buffer);
	return (line);
}
