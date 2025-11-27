/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 13:33:15 by praucq            #+#    #+#             */
/*   Updated: 2025/11/19 15:19:50 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Determine the map's dimensions and saves it in the t_map structure.
Shoud the map be deemed too small (either the width or the height < 3),
	raises an error and abort the program via map_issue()
*/
static	int	insert_dim(t_map **map, char **tmp_map)
{
	int	h;
	int	min_x;
	int	max_x;
	int	x;

	h = -1;
	min_x = ft_strlen(tmp_map[0]);
	max_x = 0;
	while (tmp_map[++h])
	{
		x = -1;
		while (tmp_map[h][++x])
		{
			if (tmp_map[h][x] != ' ' && x < min_x && tmp_map[h][x] != '\n')
				min_x = x;
			if (x > max_x && tmp_map[h][x] != ' ' && tmp_map[h][x] != '\n')
				max_x = x;
		}
	}
	(*map)->height = h;
	(*map)->width = max_x - min_x + 1;
	if ((*map)->height < 3 || (*map)->width < 3
		|| (*map)->height > 100 || (*map)->width > 100)
		map_issue(map, tmp_map, 1);
	return (min_x);
}

/*
Determine the initial location of the character
	and saves it in the t_map structure.
Raises appropriate errors and abort the program via map_issue() should :
	-No character be found.
	-Several characters be found.
*/
static	void	check_chara(t_map **map, char **tmp_map, int min_x)
{
	int	x;
	int	y;

	y = -1;
	while (tmp_map[++y])
	{
		x = min_x - 1;
		while (tmp_map[y][++x])
		{
			if (tmp_map[y][x] && ft_belongto(tmp_map[y][x], "NESW"))
			{
				if ((*map)->start_x != -1)
					map_issue(map, tmp_map, 3);
				else
				{
					(*map)->start_x = x;
					(*map)->start_y = (*map)->height - y - 1;
				}
			}
		}
	}
	if ((*map)->start_x == -1)
		map_issue(map, tmp_map, 2);
}

/*
Create a map [width] x [height] filled with ' '
*/
static	void	void_map(t_map **map, char **tmp_map)
{
	int		x;
	int		y;

	(*map)->map = (char **)ft_calloc((*map)->width, sizeof(char *));
	if (!(*map)->map)
		handle_map_allocation_error(map, tmp_map);
	x = -1;
	while (++x < (*map)->width)
	{
		(*map)->map[x] = (char *)ft_calloc((*map)->height, sizeof(char *));
		if (!(*map)->map[x])
			handle_map_allocation_error(map, tmp_map);
		y = -1;
		while (++y < (*map)->height)
			(*map)->map[x][y] = ' ';
	}
}

/*
Do the following steps in order :

	1)	Determine the map dimensions.
		Should the map be smaller than 3 cases in either the x or y axis,
			insert_dim() raises an error and abort the program.
	2)	Verify the placement of the character in the map.
		Should there be either no character or several,
			check_chara() raises an error and abort the program.
	3)	Check if all walkable cases are surrounded by either other walkable
			cases or by walls
		Should there be one that is not,
			check_walls() raises an error and abort the program.
	4)	Initialize (*map)->map with the size [width][height] via void_map()
	5)	Fill (*map)->map with the parsed map according to the new coordinates
			Note : the origin point is at the South-West
*/
void	map_checker(t_map **map, char **tmp_map)
{
	int	min_x;
	int	x;
	int	y;

	min_x = insert_dim(map, tmp_map);
	check_chara(map, tmp_map, min_x);
	check_walls(map, tmp_map, min_x);
	void_map(map, tmp_map);
	y = -1;
	while (tmp_map[++y])
	{
		x = -1;
		while (tmp_map[y][(++x) + min_x] && x < (*map)->width)
			(*map)->map[x][(*map)->height - y - 1] = tmp_map[y][x + min_x];
	}
	free_split(tmp_map);
}
