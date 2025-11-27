/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 20:10:18 by praucq            #+#    #+#             */
/*   Updated: 2025/11/05 16:01:07 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Simple function to complete an error message raised by problem()
*/
static	void	print_direction_texture(int dir, t_map **map)
{
	if (!dir)
	{
		ft_putstr_fd("North with the file : ", 2);
		ft_putstr_fd((*map)->north, 2);
	}
	else if (dir == 1)
	{
		ft_putstr_fd("East with the file : ", 2);
		ft_putstr_fd((*map)->east, 2);
	}
	else if (dir == 2)
	{
		ft_putstr_fd("South with the file : ", 2);
		ft_putstr_fd((*map)->south, 2);
	}
	else
	{
		ft_putstr_fd("West with the file : ", 2);
		ft_putstr_fd((*map)->west, 2);
	}
	write(2, "\n", 1);
}

/*
Simple error raiser, cleaner launcher and program aborter
*/
static	void	problem(int dir, t_map **map, char *curr_line, int fd)
{
	clean_gnl(fd);
	free(curr_line);
	ft_putstr_fd("Error\nFailed to open a texture file.\n", 2);
	ft_putstr_fd("The problematic direction is : ", 2);
	print_direction_texture(dir, map);
	map_cleaner(map);
	error_msg("Please, verify existence and permissions.\n");
}

/*
Simply verify if each of the given path towards the wall's
textures actually lead to existing and accessible files.

Should it fails to access file, calls problem()
which will abort the program after raising an error.
*/
void	check_textures_existence(t_map **map, char *curr_line, int fd)
{
	int	tmp_fd;

	tmp_fd = open((*map)->north, O_RDONLY);
	if (tmp_fd == -1)
		problem(0, map, curr_line, fd);
	close(fd);
	tmp_fd = open((*map)->east, O_RDONLY);
	if (tmp_fd == -1)
		problem(1, map, curr_line, fd);
	close(fd);
	tmp_fd = open((*map)->south, O_RDONLY);
	if (tmp_fd == -1)
		problem(2, map, curr_line, fd);
	close(fd);
	tmp_fd = open((*map)->west, O_RDONLY);
	if (tmp_fd == -1)
		problem(3, map, curr_line, fd);
	close(fd);
}
