/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:21:01 by praucq            #+#    #+#             */
/*   Updated: 2025/11/05 16:26:33 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/parser.h"
#include "../includes/printer.h"

/*
Simply check if the file given by the path can be opened.
If it can, returns the file descriptor 'fd'
Otherwise, calls error_fd(),
	which will in turn print an error msg and abort the program.
*/
static	int	check_file_path_validity(char *path)
{
	int	pl;
	int	fd;

	pl = ft_strlen(path);
	if (pl < 4 || path[pl - 4] != '.' || path[pl - 3] != 'c'
		|| path[pl - 2] != 'u' || path[pl - 1] != 'b')
		error_msg("Error\nNot a '.cub' file.\n");
	fd = open(path, O_RDONLY);
	if (fd == -1)
		error_fd();
	return (fd);
}

int	main(int ac, char **av)
{
	int		fd;
	t_map	*map;

	if (ac != 2)
		error_msg("Error\nProgram usage : ./cub3d <filename.cub>\n");
	fd = check_file_path_validity(av[1]);
	map = texture_and_validity_parser(fd);
	/* If we reach here, the map should be parsed properly
		and saved into map->map.
	Every single external information we needed from the .cub file is saved
		in our map structure.
	Time to do magic */

	/*
		WARNING
		WARNING
		WARNING
		I do check if the given paths to the map's walls' textures
			actually lead to existing and readable files
		BUT : That function's call is currently in comment due to
			the current lack of proper files for said textures

		  Call's location : texture_and_validity_parser(int fd) in parser_map.c
		  function's call : check_textures_existence(&map_data, curr_line, fd);
	*/

	print_map_data(map);
	/* With the function just above, we can confirm
		what we have at this point if no error occured during parsing. */

	map_cleaner(&map);
}
