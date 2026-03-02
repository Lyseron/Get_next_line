/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lyaberge <lyaberge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 03:47:25 by lyaberge          #+#    #+#             */
/*   Updated: 2025/11/23 03:47:25 by lyaberge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 3
# endif

# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

size_t	ft_strlen(char *s);
char	*assembly_and_free(char *stash[]);
char	*get_next_line(int fd);
char	*ft_strdup(char *s);
int		ft_index_of_n(char *s);
char	*line_with_n_or_all_line(char *buf);
char	*rest_after_newline(char *buf, int index_newline);
char	*ft_strjoin_and_free(char *stash, char *buf);
size_t	ft_strlcpy(char *dst, char *src, size_t size);

#endif
