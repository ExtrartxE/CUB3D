/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 19:05:17 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:30:46 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cleaner.h"

/*
Free (*map)->map, the two dimension array of size [width]x[height]
	that contains strictly the map structure.
*/
static	void	map_eraser(t_map **map)
{
	int	i;

	if ((*map)->width)
	{
		i = -1;
		while (++i < (*map)->width)
		{
			if ((*map)->map[i])
				free((*map)->map[i]);
			(*map)->map[i] = NULL;
		}
	}
	free((*map)->map);
	(*map)->map = NULL;
}

/*
Free each allocated sub-variable contained in a structure t_map.
Free the structure t_map itself.
*/
void	map_cleaner(t_map **map)
{
	if (!map)
		return ;
	if (!*map)
		return ;
	if ((*map)->east)
		free((*map)->east);
	if ((*map)->north)
		free((*map)->north);
	if ((*map)->south)
		free((*map)->south);
	if ((*map)->west)
		free((*map)->west);
	if ((*map)->floor)
		free((*map)->floor);
	if ((*map)->roof)
		free((*map)->roof);
	(*map)->east = NULL;
	(*map)->north = NULL;
	(*map)->south = NULL;
	(*map)->west = NULL;
	(*map)->floor = NULL;
	(*map)->roof = NULL;
	if ((*map)->map)
		map_eraser(map);
	free(*map);
}

/*
Calls ft_get_next_line in loop, freeing each obtained char*.
	Allows for a clean free of the static buffer of our GNL.
Once finished, close the file descriptor 'fd'
*/
void	clean_gnl(int fd)
{
	char	*to_del;

	if (fd < 1)
		return ;
	to_del = ft_get_next_line(fd);
	while (to_del)
	{
		free(to_del);
		to_del = ft_get_next_line(fd);
	}
	close(fd);
}

/*
Check if the pointer refer to a non-NULL adress.
	If so, free it.
*/
void	try_free(void *stuff)
{
	if (stuff)
		free(stuff);
}

/*
Custom free for a NULL-terminated array of char*
*/
void	free_split(char **table)
{
	int	i;

	if (table)
	{
		i = -1;
		while (table[++i])
		{
			free(table[i]);
			table[i] = NULL;
		}
		free(table);
		table = NULL;
	}
}
