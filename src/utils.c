/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:34:30 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/29 14:30:44 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	init_game(t_data *data)
{
	init_structs(data);
	init_mlx(data);
}

int	loop(t_data *data)
{
	move(data);
	clear_draw(data);
	raycast(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
	return (0);
}

char	**load_and_validate_map(const char *map_path)
{
	char	**parsed;

	parsed = parse_map_file(map_path);
	if (!parsed)
		return (NULL);
	if (!validate_map(parsed))
	{
		free_map(parsed);
		return (NULL);
	}
	return (parsed);
}
