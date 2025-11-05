/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:34:54 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:34:56 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	y;
	size_t	dst_len;
	size_t	src_len;

	i = 0;
	dst_len = ft_strlen(dst);
	src_len = ft_strlen(src);
	y = dst_len;
	if (dst_len < size - 1 && size > 0)
	{
		while (src[i] && dst_len + i < size - 1)
		{
			dst[y] = src[i];
			y++;
			i++;
		}
		dst[y] = '\0';
	}
	if (dst_len >= size)
		dst_len = size;
	return (dst_len + src_len);
}

char	*ft_strdup(const char *s)
{
	char	*new;
	size_t	i;

	i = 0;
	new = malloc(sizeof(char) * ft_strlen(s) + 1);
	if (!new)
		return (NULL);
	while (s[i] != '\0')
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

void	put_index_to_0(t_data *game)
{
	game->i = 0;
	game->j = 0;
}

int	check_if_player_win(t_data *game, int i, int j)
{
	if (game->count_collectible_cpy == game->count_player_collectible)
	{
		if (game->player_pos_x == j && game->player_pos_y == i)
			return (1);
	}
	return (0);
}

int	check_allowed_char(t_data *game)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (game->full_map[i] != NULL)
	{
		while (game->full_map[i][j] != '\0')
		{
			if (game->full_map[i][j] != 'E' && game->full_map[i][j] != '1'
				&& game->full_map[i][j] != '0' && game->full_map[i][j] != 'P'
					&& game->full_map[i][j] != 'C')
				return (1);
			j++;
		}
		j = 0;
		i++;
	}
	return (0);
}
