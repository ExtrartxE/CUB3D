/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_textures.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 15:58:44 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 15:14:11 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Checks if the color follows a RRR,GGG,BBB format.
	-From 0 to 3 digits for each primary color.
	-A comma and an arbitrary amount of spaces between each color.
	-Nothing but eventual spaces after the third primary color.
Returns 1 if the format is respected.
Returns 0 otherwise.

Warning : no digit for a primary color is returned as 'correct'.
	Eventual checking if wanted must be done at a later function.
*/
static	int	check_color(char *data, int reader)
{
	while (ft_isdigit(data[reader]))
		reader++;
	while (data[reader] && ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	if (data[reader++] != ',')
		return (0);
	while (data[reader] && ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	while (ft_isdigit(data[reader]))
		reader++;
	while (data[reader] && ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	if (data[reader++] != ',')
		return (0);
	while (data[reader] && ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	while (ft_isdigit(data[reader]))
		reader++;
	while (data[reader] && ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	if (data[reader] && data[reader] != '\n')
		return (0);
	return (1);
}

/*
Parses the data that should correspond to the texture's file's path
	in the corresponding placement inside our structure t_map.
Should it happens without trouble AND if there is nothing after the parsed path,
	returns 0;
Returns -1 if we found something else after what should correspond to the path.
Returns -2 if an allocation error occured during the parsing.
*/
static	int	parse_texture(t_map **map, int elem, char *data)
{
	int		reader;
	int		checker;
	char	*parsed;

	reader = 0;
	while (data[reader] && !ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	checker = reader;
	while (data[checker] && ft_belongto(data[checker], " \t\v\f\r"))
		checker++;
	if (data[checker] && data[checker] != '\n')
		return (-1);
	parsed = ft_substr(data, 0, reader - 1);
	if (!parsed)
		return (-2);
	if (elem == 1)
		(*map)->north = parsed;
	else if (elem == 2)
		(*map)->east = parsed;
	else if (elem == 3)
		(*map)->south = parsed;
	else if (elem == 4)
		(*map)->west = parsed;
	(*map)->elem_parsed++;
	return (0);
}

/*
If the given data refers to an already set texture, returns a positive value.
If the given data refers to a wall's texture, calls parse_texture()
	and returns that call's return.
If the given data refers to the sky's or ground's color,
	calls the corresponding set_roof or set_floor()
	and returns that call's return.
*/
static	int	parse_line(t_map **map, int elem, char *data)
{
	int	reader;

	if ((elem < 5 && !ft_belongto(data[2], " \t\v\f\r"))
		|| (elem > 4 && !ft_belongto(data[1], " \t\v\f\r")))
		return (-1);
	if ((elem == 1 && (*map)->north) || (elem == 2 && (*map)->east)
		|| (elem == 3 && (*map)->south) || (elem == 4 && (*map)->west)
		|| (elem == 5 && (*map)->floor[0] >= 0)
		|| (elem == 6 && (*map)->roof[0] >= 0))
		return (elem);
	reader = 2;
	while (data[reader] && ft_belongto(data[reader], " \t\v\f\r"))
		reader++;
	if (!data[reader] || data[reader] == '\n')
		return (-1);
	if (elem < 5)
		return (parse_texture(map, elem, &data[reader]));
	if (elem > 4 && check_color(&data[reader], 0))
	{
		if (elem == 5)
			return (set_floor(map, &data[reader]));
		else
			return (set_roof(map, &data[reader]));
	}
	return (-1);
}

/*
	Check if the line starts by one of
		the texture's first part of their respective format.
	If it does not, it means the file it comes from does not respect
		the required format and/or is corrupted.
		An error shall thus be raised and the program will be aborted.
	Also obtain information if a texture is set twice
		and similarely raise an error and abort the program if so.
*/
static	void	parser_checker(t_map **map, char *line, int fd)
{
	int	reader;
	int	doubly;

	doubly = 0;
	reader = 0;
	while (line[reader] && ft_belongto(line[reader], " \t\v\f\r"))
		reader++;
	if (!ft_strncmp(&line[reader], "NO", 2))
		doubly = parse_line(map, 1, &line[reader]);
	else if (!ft_strncmp(&line[reader], "EA", 2))
		doubly = parse_line(map, 2, &line[reader]);
	else if (!ft_strncmp(&line[reader], "SO", 2))
		doubly = parse_line(map, 3, &line[reader]);
	else if (!ft_strncmp(&line[reader], "WE", 2))
		doubly = parse_line(map, 4, &line[reader]);
	else if (line[reader] == 'F' && ft_belongto(line[reader + 1], " \t\v\f\r"))
		doubly = parse_line(map, 5, &line[reader]);
	else if (line[reader] == 'C' && ft_belongto(line[reader + 1], " \t\v\f\r"))
		doubly = parse_line(map, 6, &line[reader]);
	else
		error_corrupt_or_missing(fd, map, line);
	if (doubly > 0)
		error_double_texture(fd, map, line);
	if (doubly < 0)
		error_texture(doubly, fd, map, line);
}

/*
Allocate memory for and initialize the structure t_map.
Calls parser_checker on all non-empty lines obtained through ft_get_next_line()
	until we obtained the 6 differents textures required.
	Should a problem occurs during this parsing, it shall be detected and dealt
		with inside parser_checker() and its sub-functions.
	Problems include :
		-Missing texture despite reaching a line seemingly coming from the map.
		-Texture set twice.
		-Corrupted line.
		-Line non-conform to the format.
		-End of file before getting all 6 textures.
Calls check_textures_existence() in order to determine if the parsed textures
	exist. If they don't, the program will be aborted inside that call.
Calls parser_map(), which will add the map's architecture
	to the t_map structure and close the file descriptor 'fd'.

Returns a pointer to the structure t_map if everything has been obtained
	from the file without problem.
*/
t_map	*texture_and_validity_parser(int fd)
{
	char	*curr_line;
	t_map	*map_data;

	map_data = create_empty_map();
	if (!map_data)
		close(fd);
	if (!map_data)
		error_msg("Error\nMap's memory allocation error.\n");
	curr_line = ft_get_next_line(fd);
	while (curr_line && map_data->elem_parsed < 6)
	{
		if (!is_empty(curr_line))
			parser_checker(&map_data, curr_line, fd);
		free(curr_line);
		curr_line = ft_get_next_line(fd);
	}
	parser_map(&map_data, curr_line, fd);
	return (map_data);
}
