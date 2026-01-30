/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 20:21:47 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/29 15:50:33 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static int	is_valid_texture_path(const char *path)
{
	if (!path || ft_strlen(path) <= 2)
		return (0);
	if (!ft_strchr(path, '.'))
		return (0);
	if (!ft_strchr(path, '/'))
		return (0);
	return (1);
}

static int	assign_texture(char *raw, char **slot, const char *dup_msg,
		const char *invalid_msg)
{
	char	*trimmed;

	if (*slot)
		return (ft_putstr_fd((char *)dup_msg, 2), 0);
	trimmed = ft_strtrim(raw, " \t\n");
	if (!trimmed || trimmed[0] == '\0' || !is_valid_texture_path(trimmed))
	{
		free(trimmed);
		ft_putstr_fd((char *)invalid_msg, 2);
		return (0);
	}
	*slot = trimmed;
	return (1);
}

int	process_texture_line(char *line, t_data *data)
{
	if (line[0] == 'N' && line[1] == 'O' && line[2] == ' ')
		return (assign_texture(line + 3, &data->map->north_texture,
				"[cub3d] error: duplicate north texture definition\n",
				"[cub3d] error: invalid north texture path\n"));
	else if (line[0] == 'S' && line[1] == 'O' && line[2] == ' ')
		return (assign_texture(line + 3, &data->map->south_texture,
				"[cub3d] error: duplicate south texture definition\n",
				"[cub3d] error: invalid south texture path\n"));
	else if (line[0] == 'W' && line[1] == 'E' && line[2] == ' ')
		return (assign_texture(line + 3, &data->map->west_texture,
				"[cub3d] error: duplicate west texture definition\n",
				"[cub3d] error: invalid west texture path\n"));
	else if (line[0] == 'E' && line[1] == 'A' && line[2] == ' ')
		return (assign_texture(line + 3, &data->map->east_texture,
				"[cub3d] error: duplicate east texture definition\n",
				"[cub3d] error: invalid east texture path\n"));
	return (1);
}

int	read_textures_from_fd(int fd, t_data *data)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (!process_texture_line(line, data))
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

int	validate_textures(t_data *data)
{
	if (!data->map->north_texture)
		return (ft_putstr_fd("[cub3d] error: missing north texture (NO path)\n",
				2), 0);
	if (!data->map->south_texture)
		return (ft_putstr_fd("[cub3d] error: missing south texture (SO path)\n",
				2), 0);
	if (!data->map->west_texture)
		return (ft_putstr_fd("[cub3d] error: missing west texture (WE path)\n",
				2), 0);
	if (!data->map->east_texture)
		return (ft_putstr_fd("[cub3d] error: missing east texture (EA path)\n",
				2), 0);
	return (1);
}
