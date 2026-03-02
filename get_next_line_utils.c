/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lyaberge <lyaberge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 01:28:17 by lyaberge          #+#    #+#             */
/*   Updated: 2025/11/23 01:28:17 by lyaberge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strdup(char *s)
{
	size_t	i;
	char	*tab;

	if (!s)
		return (NULL);
	tab = malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while (s[i])
	{
		tab[i] = s[i];
		i++;
	}
	tab[i] = '\0';
	return (tab);
}

int	ft_index_of_n(char *s)
{
	int	i;

	if (!s)
		return (-1);
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*line_with_n_or_all_line(char *buf)
{
	char	*tab;
	int		index_n;

	if (!buf || buf[0] == '\0')
		return (NULL);
	tab = NULL;
	index_n = ft_index_of_n(buf);
	if (index_n == -1)
	{
		tab = malloc(sizeof(char) * (ft_strlen(buf) + 1));
		if (!tab)
			return (NULL);
		ft_strlcpy(tab, buf, (ft_strlen(buf) + 1));
	}
	else if (index_n >= 0)
	{
		tab = malloc(sizeof(char) * (index_n + 2));
		if (!tab)
			return (NULL);
		ft_strlcpy(tab, buf, index_n + 2);
	}
	return (tab);
}

char	*rest_after_newline(char *buf, int index_newline)
{
	char	*tab;
	int		index_after_n;
	int		size;
	int		i;

	if (!buf || buf[0] == '\0')
		return (NULL);
	size = ft_strlen(buf) - (index_newline + 1);
	if (size <= 0)
		return (NULL);
	tab = malloc(sizeof(char) * (size + 1));
	if (!tab)
		return (NULL);
	index_after_n = index_newline + 1;
	i = 0;
	while (buf[index_after_n])
	{
		tab[i] = buf[index_after_n];
		i++;
		index_after_n++;
	}
	tab[i] = '\0';
	return (tab);
}

char	*ft_strjoin_and_free(char *stash, char *buf)
{
	char	*tab;
	int		i;
	int		j;
	int		size;

	if (!stash)
		return (ft_strdup(buf));
	size = ft_strlen(stash) + ft_strlen(buf);
	tab = malloc(sizeof(char) * (size + 1));
	if (!tab)
		return (free(stash), NULL);
	i = 0;
	while (stash[i])
	{
		tab[i] = stash[i];
		i++;
	}
	j = 0;
	while (buf[j])
		tab[i++] = buf[j++];
	tab[i] = '\0';
	free(stash);
	return (tab);
}
