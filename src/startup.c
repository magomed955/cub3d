/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   startup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 15:02:49 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/28 16:57:13 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	validate_map(char **parsed)
{
	t_invalid_pos	invalid_pos;
	int				players;

	if (!validate_map_chars(parsed, &invalid_pos))
	{
		printf("[cub3d] invalid map: unexpected character '%c' "
			"at position (%d, %d)\n",
			invalid_pos.ch, invalid_pos.row, invalid_pos.col);
		return (0);
	}
	if (!is_map_enclosed(parsed))
	{
		printf("[cub3d] invalid map: map is not enclosed by walls "
			"or contains holes\n");
		return (0);
	}
	players = count_players(parsed);
	if (players != 1)
	{
		printf("[cub3d] invalid map: expected exactly 1 player "
			"start (N/S/E/W), found %d\n", players);
		return (0);
	}
	return (1);
}

void	setup_hooks(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key_press, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	mlx_hook(data->win, 17, 0L, handle_close, data);
}
