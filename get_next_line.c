/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsmalala <tsmalala@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 10:44:51 by tsmalala          #+#    #+#             */
/*   Updated: 2026/02/26 15:10:57 by tsmalala         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_file(int fd, char *buffer)
{
	char	*cup_buffer;
	int		bytes_read;
	char	*temp;

	cup_buffer = malloc(BUFFER_SIZE + 1);
	if (!cup_buffer)
		return (NULL);
	while (!buffer || !ft_strchr(buffer, '\n'))
	{
		bytes_read = read(fd, cup_buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(cup_buffer);
			free(buffer);
			return (NULL);
		}
		if (bytes_read == 0)
			break ;
		cup_buffer[bytes_read] = '\0';
		temp = ft_strjoin(buffer, cup_buffer);
		free(buffer);
		buffer = temp;
	}
	free(cup_buffer);
	return (buffer);
}

static char	*extract_line(char *stash, char *rest)
{
	char	*newline_pos;
	size_t	len;
	char	*line;
	char	*new_stash;
	int		i;

	newline_pos = ft_strchr(stash, '\n');
	len = newline_pos - stash + 1;
	line = ft_substr(stash, 0, len);
	new_stash = ft_substr(stash, len, ft_strlen(stash) - len);
	free(stash);
	i = 0;
	while (new_stash[i])
	{
		rest[i] = new_stash[i];
		i++;
	}
	rest[i] = '\0';
	free(new_stash);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	rest[BUFFER_SIZE + 1];
	char		*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (rest[0])
	{
		stash = ft_strdup(rest);
		rest[0] = '\0';
	}
	else
		stash = ft_strdup("");
	stash = read_file(fd, stash);
	if (!stash || !stash[0])
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash, rest);
	return (line);
}
