/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 15:33:54 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/29 15:24:41 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	trim_whitespace(char *str)
{
	int	i;
	int	j;
	int	len;

	if (!str)
		return ;
	i = 0;
	while (str[i] && (str[i] == ' ' || str[i] == '\t'))
		i++;
	j = 0;
	while (str[i])
	{
		str[j] = str[i];
		i++;
		j++;
	}
	str[j] = '\0';
	len = j - 1;
	while (len >= 0 && (str[len] == ' ' || str[len] == '\t'
			|| str[len] == '\n' || str[len] == '\r'))
	{
		str[len] = '\0';
		len--;
	}
}

char	*get_next_token(char **str_ptr, const char *delim)
{
	char	*start;
	char	*end;

	if (!str_ptr || !*str_ptr)
		return (NULL);
	start = *str_ptr;
	while (*start && ft_strchr(delim, *start))
		start++;
	if (!*start)
	{
		*str_ptr = NULL;
		return (NULL);
	}
	end = start;
	while (*end && !ft_strchr(delim, *end))
		end++;
	if (*end)
	{
		*end = '\0';
		*str_ptr = end + 1;
	}
	else
		*str_ptr = NULL;
	return (start);
}

char	*ft_strtok_r(char *str, const char *delim, char **saveptr)
{
	if (str)
		*saveptr = str;
	return (get_next_token(saveptr, delim));
}

int	parse_rgb_token(char *token, int *out)
{
	trim_whitespace(token);
	if (!is_valid_number_string(token))
		return (0);
	*out = ft_atoi(token);
	return (1);
}

int	parse_rgb_values(char *copy, int *r, int *g, int *b)
{
	char	*token;
	char	*saveptr;
	int		count;

	*r = -1;
	*g = -1;
	*b = -1;
	count = 0;
	token = ft_strtok_r(copy, ",", &saveptr);
	while (token && count < 3)
	{
		if ((count == 0 && !parse_rgb_token(token, r))
			|| (count == 1 && !parse_rgb_token(token, g))
			|| (count == 2 && !parse_rgb_token(token, b)))
			return (0);
		token = ft_strtok_r(NULL, ",", &saveptr);
		count++;
	}
	trim_whitespace(token);
	if (token && token[0] != '\0')
		return (0);
	return (count == 3);
}
