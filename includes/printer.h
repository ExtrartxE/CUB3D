/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:15:20 by praucq            #+#    #+#             */
/*   Updated: 2025/12/10 15:07:45 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRINTER_H
# define PRINTER_H

# include "struct/map.h"
# include "struct/simulation.h"

void	print_map_data(t_map *map);
void	print_simu_data(t_simu *simu);

#endif