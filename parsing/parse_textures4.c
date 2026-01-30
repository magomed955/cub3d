/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures4.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 12:25:44 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/30 09:25:38 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	is_valid_rgb_value(int value)
{
	return (value >= 0 && value <= 255);
}

int	is_valid_number_string(const char *str)
{
	int	i;

	if (!str || str[0] == '\0')
		return (0);
	i = 0;
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

int	validate_colors(t_data *data, int has_floor, int has_ceiling)
{
	if (!has_floor)
	{
		ft_putstr_fd("[cub3d] error: missing floor color definition "
			"(F R,G,B)\n", 2);
		return (0);
	}
	if (!has_ceiling)
	{
		ft_putstr_fd("[cub3d] error: missing ceiling color definition "
			"(C R,G,B)\n", 2);
		return (0);
	}
	return (1);
}

int	parse_rgb_color_strict(const char *str, int *out_color)
{
	char	*copy;
	int		r;
	int		g;
	int		b;

	if (!str || !out_color)
		return (0);
	copy = ft_strdup(str);
	if (!copy)
		return (0);
	trim_whitespace(copy);
	if (!parse_rgb_values(copy, &r, &g, &b) || !is_valid_rgb_value(r)
		|| !is_valid_rgb_value(g) || !is_valid_rgb_value(b))
	{
		free(copy);
		return (0);
	}
	free(copy);
	*out_color = (r << 16) | (g << 8) | b;
	return (1);
}

int	parse_colors(const char *path, t_data *data)
{
	int	fd;
	int	has_floor;
	int	has_ceiling;

	if (!path || !data)
		return (0);
	has_floor = 0;
	has_ceiling = 0;
	data->floor_color = 0x404040;
	data->ceiling_color = 0x000000;
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	if (!read_colors_from_fd(fd, data, &has_floor, &has_ceiling))
	{
		close(fd);
		return (0);
	}
	close(fd);
	return (validate_colors(data, has_floor, has_ceiling));
}
