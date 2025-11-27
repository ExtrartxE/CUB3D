/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 20:03:18 by praucq            #+#    #+#             */
/*   Updated: 2025/11/05 15:51:04 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Simple cleaning and aborting process used in last_file_check()
*/
static	void	cleaning_and_exit_failure(t_map **map, char *curr_line,
	char *big, int fd)
{
	map_cleaner(map);
	free(curr_line);
	free(big);
	clean_gnl(fd);
	exit(EXIT_FAILURE);
}

/*
If everything obtained via further ft_get_next_line() are empty line,
	simply close the file descriptor 'fd'
Otherwise, roughly determines if the map was scinded or if it is corruption
	raises the appropriate error, close 'fd' and abort the program.
*/
static	void	last_file_check(t_map **map, char *curr_line, char *big, int fd)
{
	int	abort;

	abort = 0;
	if (is_not_map_line(curr_line))
		error_map_corrupted(map, curr_line, big, fd);
	while (curr_line && is_empty(curr_line))
	{
		free(curr_line);
		curr_line = ft_get_next_line(fd);
	}
	if (curr_line && !is_not_map_line(curr_line))
	{
		ft_putstr_fd("Error\nThe map seems to be divided in parts.\n", 2);
		abort = 1;
	}
	else if (curr_line)
	{
		ft_putstr_fd("Error\nData or corruption found after the map.\n", 2);
		abort = 1;
	}
	if (abort)
		cleaning_and_exit_failure(map, curr_line, big, fd);
	if (curr_line)
		free(curr_line);
	clean_gnl(fd);
}

/*
If the memory allocation fails, calls handle_allocation_error()
	to raise the error and abort the program.
If a line from the file is found to not follow the map's format, calls
	an appropriate function to handle it and abort the program if necessary.
If an empty line is found, considers the map to be "finished" and verify
	that only empty lines are found afterwards using last_file_check().
	This last_file_check() will consider any non-empty line found as an error
		and also close the file descriptor.
Creates a single big char* with all the map's lines.
Replaces any of the special ASCII spaces by regular spaces (except '\n').
Returns a new NULL-terminated char* array created with ft_split().
*/
static	char	**get_full_map(t_map **map, char *curr_line, int fd)
{
	char	*big_string;
	char	**ret;
	int		reader;

	if (is_not_map_line(curr_line))
		handle_not_map_line(map, curr_line, fd);
	big_string = ft_strdup_and_free(curr_line);
	if (big_string)
		curr_line = ft_get_next_line(fd);
	while (curr_line && !is_empty(curr_line)
		&& !is_not_map_line(curr_line) && big_string)
	{
		big_string = ft_strjoin_and_free(big_string, curr_line);
		curr_line = ft_get_next_line(fd);
	}
	if (!big_string)
		handle_allocation_error(map, curr_line, fd);
	last_file_check(map, curr_line, big_string, fd);
	reader = -1;
	while (big_string[++reader])
		if (ft_belongto(big_string[reader], "\t\v\f\r"))
			big_string[reader] = ' ';
	ret = ft_split(big_string, '\n');
	free(big_string);
	return (ret);
}

/*
We are right after adding all the textures datas.

Once this function is called, the reminder of the file must contain ONLY
	empty lines and the map's architecture.
Should the reminder contains only empty lines, raises an error and abort.
Calls get_full_map() to obtain a NULL-terminated array of char*
If an error aside from a final allocation error occurs,
	it is dealt with inside get_full_map()
If an allocation error occurs at the final step of get_full_map()
	calls the error function handle_allocation_error(),
		which will raise an error and abort the program.
Finish by calling map_checker(), which will add the map_architexture inside the
	t_map structure and check if all the architecture's requirements are met.
*/
void	parser_map(t_map **map, char *curr_line, int fd)
{
	char	**entire_map;

	while (curr_line && is_empty(curr_line))
	{
		free(curr_line);
		curr_line = ft_get_next_line(fd);
	}
	if (!curr_line)
	{
		map_cleaner(map);
		error_msg("Error\nMap missing.\n");
	}
	entire_map = get_full_map(map, curr_line, fd);
	if (!entire_map)
		handle_allocation_error(NULL, NULL, -1);
	map_checker(map, entire_map);
}
