/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 16:10:25 by praucq            #+#    #+#             */
/*   Updated: 2025/10/30 10:53:11 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_H
# define ERROR_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"

# include "cleaner.h"

/*	error.c	*/
void	error_msg(char *str);
void	error_fd(void);
void	error_map_corrupted(t_map **map, char *line, char *big, int fd);

/*	error_textures.c	*/
void	error_corrupt_or_missing(int fd, t_map **map, char *line);
void	error_double_texture(int fd, t_map **map, char *line);
void	error_texture(int doubly, int fd, t_map **map, char *line);

#endif