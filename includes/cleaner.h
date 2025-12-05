/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:43:49 by praucq            #+#    #+#             */
/*   Updated: 2025/12/05 04:17:52 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLEANER_H
# define CLEANER_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../gnl/ft_get_next_line.h"

typedef struct s_simu	t_simu;

# include "struct/map.h"

/*	cleaner.c	*/
void	map_cleaner(t_map **map);
void	clean_gnl(int fd);
void	try_free(void *stuff);
void	free_split(char **table);

/*	quitter.c	*/
int		close_program1(int keycode, t_simu *simu);
int		close_program2(t_simu *simu);

#endif