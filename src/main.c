/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 21:50:53 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/30 10:05:53 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static int	init_map_and_parse(t_data *data, const char *map_path)
{
	char		**parsed;

	init_map(data);
	if (!data->map)
		return (1);
	parsed = load_and_validate_map(map_path);
	if (!parsed)
		return (free(data->map), 1);
	data->map->map = parsed;
	if (!parse_colors(map_path, data))
		return (free_map(parsed), free(data->map), 1);
	return (0);
}

static int	parse_textures_or_exit(const char *map_path, t_data *data)
{
	if (!parse_textures_strict(map_path, data))
	{
		free_map(data->map->map);
		free(data->map->north_texture);
		free(data->map->south_texture);
		free(data->map->east_texture);
		free(data->map->west_texture);
		free(data->map);
		return (1);
	}
	return (0);
}

static void	start_game(t_data *data)
{
	init_game(data);
	load_textures(data);
	init_player(data->player);
	place_player_from_map(data->player, data->map->map);
	setup_hooks(data);
	mlx_loop_hook(data->mlx, loop, data);
	mlx_loop(data->mlx);
}

int	main(int argc, char **argv)
{
	t_data		data;
	const char	*map_path;

	if (argc != 2)
	{
		printf("Usage: ./cub3d maps/map.map.cub \n");
		return (1);
	}
	map_path = argv[1];
	if (wrong_map_path(map_path))
	{
		printf("Invalid map file extension. Use .cub files only.\n");
		return (1);
	}
	if (init_map_and_parse(&data, map_path))
		return (1);
	if (parse_textures_or_exit(map_path, &data))
		return (1);
	start_game(&data);
	return (0);
}
