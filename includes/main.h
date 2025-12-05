/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:29:36 by praucq            #+#    #+#             */
/*   Updated: 2025/12/05 04:04:16 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <math.h>

# include "../mlx_linux/mlx.h"

# include "../libft/libft.h"
# include "../gnl/ft_get_next_line.h"

# include "struct/map.h"
# include "struct/simulation.h"
# include "struct/mlx_data.h"
# include "parser.h"

# include "hooks.h"
# include "walking.h"
# include "collision.h"

# include "utils.h"
# include "printer.h"

# include "error.h"
# include "cleaner.h"

#endif