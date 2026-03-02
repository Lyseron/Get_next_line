/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lyaberge <lyaberge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 03:44:14 by lyaberge          #+#    #+#             */
/*   Updated: 2025/11/23 03:44:14 by lyaberge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

size_t	ft_strlcpy(char *dst, char *src, size_t size)
{
	size_t	i;
	size_t	src_len;

	src_len = ft_strlen(src);
	if (size == 0)
		return (src_len);
	i = 0;
	if (src_len != 0)
	{
		while (i < size - 1 && src[i] != '\0')
		{
			dst[i] = src[i];
			i++;
		}
	}
	dst[i] = '\0';
	return (src_len);
}

char	*assembly_and_free(char *pstash[])
{
	char	*line;
	char	*old_stash;
	int		index_n;

	if (!pstash || !pstash[0] || pstash[0][0] == '\0')
		return (NULL);
	line = line_with_n_or_all_line(pstash[0]);
	if (!line)
		return (free(pstash[0]), pstash[0] = NULL, NULL);
	index_n = ft_index_of_n(pstash[0]);
	if (index_n == -1)
		return (free(pstash[0]), pstash[0] = NULL, line);
	{
		old_stash = pstash[0];
		pstash[0] = rest_after_newline(old_stash, index_n);
		free(old_stash);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash = NULL;
	int			bytes_read;
	char		*buf;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (NULL);
	bytes_read = 1;
	while (ft_index_of_n(stash) == -1 && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read <= 0)
			break ;
		buf[bytes_read] = '\0';
		stash = ft_strjoin_and_free(stash, buf);
		if (!stash)
			return (free(buf), NULL);
	}
	free(buf);
	if (bytes_read < 0)
		return (free(stash), stash = NULL, NULL);
	return (assembly_and_free(&stash));
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;
//
// 	fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 		return (1);
//
// 	while ((line = get_next_line(fd)) != NULL)
// 	{
// 		printf("%s", line);
// 		free(line);
// 	}
// 	close(fd);
// 	return (0);
// }
