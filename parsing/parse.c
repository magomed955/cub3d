/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 16:12:03 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/28 16:26:41 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

char	**parse_map_file(const char *path)
{
	int		fd;
	char	**lines;

	if (!path)
		return (NULL);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	lines = read_map_fd(fd);
	close(fd);
	return (lines);
}

void	free_map(char **map)
{
	size_t	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	trim_newline(char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return ;
	while (s[i])
		i++;
	while (i > 0 && (s[i - 1] == '\n' || s[i - 1] == '\r'))
	{
		s[i - 1] = '\0';
		i--;
	}
}

int	is_map_line(const char *s)
{
	int	seen_one;

	seen_one = 0;
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == '1')
			seen_one = 1;
		else if (!ft_strchr("01NSEW \t", *s))
			return (0);
		s++;
	}
	return (seen_one);
}
