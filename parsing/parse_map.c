/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:35:03 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/29 14:42:43 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	extend_lines(t_map_state *state)
{
	size_t	newcap;
	char	**tmp;

	if (!state)
		return (0);
	if (state->cap == 0)
		newcap = 8;
	else
		newcap = state->cap * 2;
	if (state->size >= newcap)
		newcap *= 2;
	tmp = malloc(sizeof(char *) * newcap);
	if (!tmp)
		return (0);
	if (state->lines)
	{
		ft_memcpy(tmp, state->lines, sizeof(char *) * state->size);
		free(state->lines);
	}
	state->lines = tmp;
	state->cap = newcap;
	return (1);
}

int	append_line(t_map_state *state, const char *line)
{
	if (!line || !state)
		return (0);
	if (state->size + 1 >= state->cap)
	{
		if (!extend_lines(state))
			return (0);
	}
	state->lines[state->size] = ft_strdup(line);
	if (!state->lines[state->size])
		return (0);
	state->size++;
	return (1);
}

int	process_line(char *line, t_map_state *state)
{
	if (!line || !state)
		return (0);
	if (!state->in_map)
	{
		if (is_map_line(line))
			state->in_map = 1;
		else if (!is_valid_header_line(line))
		{
			ft_putstr_fd(
				"[cub3d] error: invalid line before map\n", 2);
			return (0);
		}
	}
	if (state->in_map)
	{
		if (line[0] == '\0')
		{
			ft_putstr_fd("[cub3d] error: empty line inside map\n", 2);
			return (0);
		}
		if (!append_line(state, line))
			return (0);
	}
	return (1);
}

int	read_map_loop(int fd, t_map_state *state)
{
	char	*line;

	if (fd < 0 || !state)
		return (0);
	line = get_next_line(fd);
	while (line)
	{
		trim_newline(line);
		if (!process_line(line, state))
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

char	**read_map_fd(int fd)
{
	t_map_state	state;

	if (fd < 0)
		return (NULL);
	state.size = 0;
	state.cap = 8;
	state.in_map = 0;
	state.lines = malloc(sizeof(char *) * (state.cap + 1));
	if (!state.lines)
		return (NULL);
	if (!read_map_loop(fd, &state))
	{
		free_map_state(&state);
		return (NULL);
	}
	state.lines[state.size] = NULL;
	return (state.lines);
}
