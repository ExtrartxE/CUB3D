/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 16:51:40 by praucq            #+#    #+#             */
/*   Updated: 2025/11/04 20:12:38 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../gnl/ft_get_next_line.h"

# include "struct/map.h"
# include "error.h"
# include "cleaner.h"

/*	parser_map.c	*/
void	parser_map(t_map **map, char *curr_line, int fd);

/*	parser_textures.c	*/
t_map	*texture_and_validity_parser(int fd);

/*	parser_utils.c	*/
int		ft_belongto(char c, char *set);
int		is_empty(char *str);
int		is_not_map_line(char *line);
char	*ft_strdup_and_free(char *s);
char	*ft_strjoin_and_free(char *s1, char *s2);

/*	map_issues_handlers.c*/
void	handle_not_map_line(t_map **map, char *curr_line, int fd);
void	handle_allocation_error(t_map **map, char *curr_line, int fd);
void	handle_map_allocation_error(t_map **map, char **tmp_map);
void	map_issue(t_map **map, char **tmp_map, int index);

/*	map_checker.c	*/
void	map_checker(t_map **map, char **tmp_map);

/*	map_wall_checker.c	*/
void	check_walls(t_map **map, char **tmp_map, int min_x);

/*	check_textures.c	*/
void	check_textures_existence(t_map **map, char *curr_line, int fd);

#endif