/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 16:40:41 by praucq            #+#    #+#             */
/*   Updated: 2025/11/05 16:04:28 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/error.h"
#include "../../includes/parser.h"
#include "../../includes/cleaner.h"

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	error_corrupt_or_missing(int fd, t_map **map, char *line)
{
	int	reader;

	reader = 0;
	while (line[reader] && ft_belongto(line[reader], "0123456789 \t\v\f\r"))
		reader++;
	if (line[reader] && line[reader] != '\n')
		error_texture(-1, fd, map, line);
	clean_gnl(fd);
	free(line);
	ft_putstr_fd("Error\nA line appearing to belong to the map was found b", 2);
	ft_putstr_fd("efore all textures were set.\nOne missing texture is : ", 2);
	if (!(*map)->north)
		ft_putstr_fd("NO\n", 2);
	else if (!(*map)->east)
		ft_putstr_fd("EA\n", 2);
	else if (!(*map)->south)
		ft_putstr_fd("SO\n", 2);
	else if (!(*map)->west)
		ft_putstr_fd("WE\n", 2);
	else if ((*map)->floor[0] == -1)
		ft_putstr_fd("F\n", 2);
	else if ((*map)->roof[0] == -1)
		ft_putstr_fd("C\n", 2);
	map_cleaner(map);
	exit(EXIT_FAILURE);
}

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	error_double_texture(int fd, t_map **map, char *line)
{
	clean_gnl(fd);
	map_cleaner(map);
	ft_putstr_fd("Error\nThe .cub file tries to set the same texture twice", 2);
	ft_putstr_fd(", the problematic line is :\n", 2);
	ft_putstr_fd(line, 2);
	if (line[ft_strlen(line) - 1] != '\n')
		ft_putchar_fd('\n', 2);
	free(line);
	exit(EXIT_FAILURE);
}

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	error_texture(int doubly, int fd, t_map **map, char *line)
{
	clean_gnl(fd);
	map_cleaner(map);
	if (doubly == -1)
	{
		ft_putstr_fd("Error\nThe map is corrupted. ", 2);
		ft_putstr_fd("The problematic line is :\n", 2);
		ft_putstr_fd(line, 2);
		if (line[ft_strlen(line) - 1] != '\n')
			ft_putchar_fd('\n', 2);
	}
	else if (doubly == -2)
	{
		ft_putstr_fd("Error\nAn allocation error occured ", 2);
		ft_putstr_fd("while parsing the textures' path.\n", 2);
	}
	free(line);
	exit(EXIT_FAILURE);
}
