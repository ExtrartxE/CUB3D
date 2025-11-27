/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_wall_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 14:55:30 by praucq            #+#    #+#             */
/*   Updated: 2025/11/05 15:51:35 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Returns (1) if the cases around it are voids
Returns (0) if the cases around it are either walkable or walls

	The (x = 0) has already been checked prior to this function
		=> No risk of segfault due to "tmp_map[y][x - 1]"
	The (y = 0) has also been checked
*/
static	int	check_neighbor(char **tmp_map, int y, int x)
{
	int	reader;

	if (!tmp_map[y + 1])
		return (1);
	if (!tmp_map[y][x + 1] || ft_belongto(tmp_map[y][x + 1], " \n")
		|| tmp_map[y][x - 1] == ' ')
		return (1);
	reader = 0;
	while (tmp_map[y - 1][reader] && tmp_map[y + 1][reader] && reader < x)
		reader++;
	if (reader != x)
		return (1);
	if (!tmp_map[y + 1][x] || !tmp_map[y - 1][x])
		return (1);
	if (ft_belongto(tmp_map[y - 1][x], " \n"))
		return (1);
	if (ft_belongto(tmp_map[y + 1][x], " \n"))
		return (1);
	return (0);
}

/*
Should a walkable area be next to a void,
	raises an error and abort.
*/
void	check_walls(t_map **map, char **tmp_map, int min_x)
{
	int	x;
	int	y;

	y = 0;
	x = min_x - 1;
	while (tmp_map[0][++x])
		if (tmp_map[0][x] && ft_belongto(tmp_map[0][x], "0NESW"))
			map_issue(map, tmp_map, 4);
	while (++y < (*map)->height)
	{
		if (tmp_map[y][min_x] && ft_belongto(tmp_map[y][min_x], "0NESW"))
			map_issue(map, tmp_map, 4);
		x = min_x;
		while (tmp_map[y][++x])
		{
			if (tmp_map[y][x] && ft_belongto(tmp_map[y][x], "0NESW"))
				if (check_neighbor(tmp_map, y, x))
					map_issue(map, tmp_map, 4);
		}
	}
}
