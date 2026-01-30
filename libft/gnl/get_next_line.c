/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 16:03:53 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/19 22:36:47 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../get_next_line.h"

void	*ft_memcpy_gnl(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*char_dest;
	unsigned char	*char_src;

	char_dest = (unsigned char *)dest;
	char_src = (unsigned char *)src;
	i = 0;
	if (n == 0 && !dest && !src)
		return (NULL);
	while (i < n)
	{
		char_dest[i] = char_src[i];
		i++;
	}
	return (dest);
}

char	*read_file(int fd, char *backup)
{
	char	*buf;
	ssize_t	bytes_read;

	if (!backup)
		backup = ft_calloc(1, 1);
	if (!backup)
		return (NULL);
	buf = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
		return (free(backup), NULL);
	bytes_read = 1;
	while (!ft_strchr_gnl(backup, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buf), free(backup), NULL);
		buf[bytes_read] = '\0';
		backup = ft_strjoin_gnl(backup, buf);
		if (!backup)
			break ;
	}
	free(buf);
	return (backup);
}

char	*gets_line(char *backup)
{
	char	*line;
	size_t	len;

	if (!backup || !*backup)
		return (NULL);
	len = 0;
	while (backup[len] && backup[len] != '\n')
		len++;
	line = (char *)malloc((len + (backup[len] == '\n') + 1) * sizeof(char));
	if (!line)
		return (NULL);
	ft_memcpy_gnl(line, backup, len + (backup[len] == '\n'));
	line[len + (backup[len] == '\n')] = '\0';
	return (line);
}

char	*ft_reset_backup(char *backup)
{
	char	*new_backup;
	size_t	i;
	size_t	len;

	i = 0;
	while (backup[i] && backup[i] != '\n')
		i++;
	if (!backup[i])
		return (free(backup), NULL);
	len = ft_strlen_gnl(backup + i + 1);
	new_backup = (char *)malloc((len + 1) * sizeof(char));
	if (!new_backup)
		return (free(backup), NULL);
	ft_memcpy_gnl(new_backup, backup + i + 1, len);
	new_backup[len] = '\0';
	free(backup);
	return (new_backup);
}

char	*get_next_line(int fd)
{
	static char	*backup;
	char		*line;

	if (fd == -1)
	{
		free(backup);
		backup = NULL;
		return (NULL);
	}
	if (BUFFER_SIZE <= 0)
		return (NULL);
	backup = read_file(fd, backup);
	if (!backup)
		return (NULL);
	line = gets_line(backup);
	backup = ft_reset_backup(backup);
	if (!line)
	{
		free(backup);
		backup = NULL;
	}
	return (line);
}
