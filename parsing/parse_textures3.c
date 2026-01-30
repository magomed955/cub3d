/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures3.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 16:01:56 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/29 15:49:57 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static int	handle_floor_color(char *line, t_data *data, int *has_floor)
{
	int	ok;

	if (*has_floor)
	{
		ft_putstr_fd(
			"[cub3d] error: duplicate floor color definition\n", 2);
		return (0);
	}
	ok = parse_rgb_color_strict(line + 2, &data->floor_color);
	if (!ok)
	{
		ft_putstr_fd("[cub3d] error: invalid floor color format\n", 2);
		return (0);
	}
	*has_floor = 1;
	return (1);
}

static int	handle_ceiling_color(char *line, t_data *data, int *has_ceiling)
{
	int	ok;

	if (*has_ceiling)
	{
		ft_putstr_fd(
			"[cub3d] error: duplicate ceiling color definition\n", 2);
		return (0);
	}
	ok = parse_rgb_color_strict(line + 2, &data->ceiling_color);
	if (!ok)
	{
		ft_putstr_fd("[cub3d] error: invalid ceiling color format\n", 2);
		return (0);
	}
	*has_ceiling = 1;
	return (1);
}

int	process_color_line(char *line, t_data *data, int *has_floor,
		int *has_ceiling)
{
	if (data->ceiling_color == data->floor_color)
	{
		ft_putstr_fd(
			"[cub3d] error: ceiling and floor colors are identical\n", 2);
		return (0);
	}
	if (line[0] == 'F' && line[1] == ' ')
		return (handle_floor_color(line, data, has_floor));
	if (line[0] == 'C' && line[1] == ' ')
		return (handle_ceiling_color(line, data, has_ceiling));
	return (1);
}

int	read_colors_from_fd(int fd, t_data *data, int *has_floor, int *has_ceiling)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (!process_color_line(line, data, has_floor, has_ceiling))
		{
			get_next_line(-1);
			free(line);
			return (0);
		}
		free(line);
		line = get_next_line(fd);
	}
	return (1);
}

int	parse_textures_strict(const char *path, t_data *data)
{
	int	fd;

	if (!path || !data || !data->map)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	if (!read_textures_from_fd(fd, data))
	{
		close(fd);
		return (0);
	}
	close(fd);
	return (validate_textures(data));
}
