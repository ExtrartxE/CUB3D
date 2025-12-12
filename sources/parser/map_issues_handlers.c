/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_issues_handlers.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 12:01:21 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:31:55 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	handle_not_map_line(t_map **map, char *curr_line, int fd)
{
	int	reader;

	reader = 0;
	while (curr_line[reader] && ft_belongto(curr_line[reader], " \t\v\f\r"))
		reader++;
	if (!ft_strncmp(&curr_line[reader], "NO ", 3)
		|| !ft_strncmp(&curr_line[reader], "EA ", 3)
		|| !ft_strncmp(&curr_line[reader], "SO ", 3)
		|| !ft_strncmp(&curr_line[reader], "WE ", 3)
		|| !ft_strncmp(&curr_line[reader], "F ", 2)
		|| !ft_strncmp(&curr_line[reader], "C ", 2))
		error_double_texture(fd, map, curr_line);
	else
		error_map_corrupted(map, curr_line, NULL, fd);
}

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	handle_allocation_error(t_map **map, char *curr_line, int fd)
{
	ft_putstr_fd("Error\nA problem occured while allocating memory.\n", 2);
	if (map)
		map_cleaner(map);
	if (curr_line)
		free(curr_line);
	if (fd > 0)
		clean_gnl(fd);
	exit(EXIT_FAILURE);
}

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	handle_map_allocation_error(t_map **map, char **tmp_map)
{
	ft_putstr_fd("Error\nA problem occured while allocating memory.\n", 2);
	if (map)
		map_cleaner(map);
	if (tmp_map)
		free_split(tmp_map);
	exit(EXIT_FAILURE);
}

/*
Raises the appropriate error, cleans the memory and abort the program.

index	|	issue
--------|----------------------------------
	1	|	map too small or too big
	2	|	missing character
	3	|	several characters
	4	|	walkable section not walled off
*/
void	map_issue(t_map **map, char **tmp_map, int index)
{
	if (index == 1)
	{
		if ((*map)->height < 3 || (*map)->width < 3)
			ft_putstr_fd("Error\nThe map is too small.\n", 2);
		else
		{
			ft_putstr_fd("Error\nWe arbitrarely decided to exclude maps la", 2);
			ft_putstr_fd("rger than 100x100 for memory and playability rea", 2);
			ft_putstr_fd("sons.\nPlease, use a map of a reasonable size.\n", 2);
		}
	}
	else if (index == 2)
		ft_putstr_fd("Error\nNo character found.\n", 2);
	else if (index == 3)
		ft_putstr_fd("Error\nSeveral characters found.\n", 2);
	else if (index == 4)
		ft_putstr_fd("Error\nA void is accessible from a walkable area.\n", 2);
	map_cleaner(map);
	free_split(tmp_map);
	exit(EXIT_FAILURE);
}
