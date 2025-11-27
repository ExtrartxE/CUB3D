/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_next_line.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 14:32:05 by praucq            #+#    #+#             */
/*   Updated: 2025/10/22 16:58:20 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_GET_NEXT_LINE_H
# define FT_GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif 

size_t	ft_strlen_from_gnl(char *str);

char	*ft_get_next_line(int fd);

char	*ft_clean_buffer(char **buffer);

void	ft_bzero_from_gnl(void *mem, size_t n);

void	*ft_calloc_from_gnl(size_t count, size_t size);

char	*ft_strchr_from_gnl(const char *str, int c);

char	*ft_strjoin_from_gnl(char *s1, char *s2);

#endif
