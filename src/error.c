/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:33:09 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:33:11 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

void	check_map(t_data *game, int i, int j)
{
	if (!game->full_map)
		return ((void)exit_game(game, "map invalid\n", 1));
	if (check_allowed_char(game) == 1)
		return ((void)exit_game(game, "not allowed char\n", 1));
	if (check_if_map_is_close(game) == 1)
		return ((void)exit_game(game, "map invalid\n", 1));
	if (check_if_map_is_rectangular(game) == 1)
		return ((void)exit_game(game, "map invalid\n", 1));
	if (check_if_map_is_makeable(game, i, j) == 1)
		return ((void)exit_game(game, "map invalid\n", 1));
	if (game->count_collectible_cpy <= 0)
		return ((void)exit_game(game, "error il faut min 1 jetons\n", 1));
	if (game->coins != game->count_collectible_cpy)
		return ((void)exit_game(game, "erreur de map\n", 1));
	return ;
}

int	check_if_map_is_close(t_data *game)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (game->full_map[0][i] != '\0')
	{
		if (game->full_map[0][i] != '1')
			return (1);
		i++;
	}
	while (game->full_map[j] != NULL)
	{
		if (game->full_map[j][0] != '1')
			return (1);
		j++;
	}
	i = 0;
	if (check_if_map_close2(game, i, j) == 1)
		return (1);
	return (0);
}

int	check_if_map_close2(t_data *game, int i, int j)
{
	while (game->full_map[j - 1][i] != '\0')
	{
		if (game->full_map[j - 1][i] != '1')
			return (1);
		i++;
	}
	j = 0;
	while (game->full_map[j] != NULL)
	{
		if (game->full_map[j][i - 1] != '1')
			return (1);
		j++;
	}
	return (0);
}

int	check_if_map_is_rectangular(t_data *game)
{
	int		j;
	size_t	tmp;

	j = 0;
	while (game->full_map[j] != NULL)
	{
		tmp = ft_strlen(game->full_map[j]);
		if (game->full_map[j + 1] && tmp != ft_strlen(game->full_map[j + 1]))
			return (1);
		j++;
	}
	return (0);
}

int	check_if_map_is_makeable(t_data *game, int i, int j)
{
	static int	found_exit = 1;

	if (game->full_map2[i][j] == '1')
		return (1);
	else if (game->full_map2[i][j] == 'C')
		game->coins++;
	else if (game->full_map2[i][j] == 'E')
		found_exit = 0;
	game->full_map2[i][j] = '1';
	check_if_map_is_makeable(game, i + 1, j);
	check_if_map_is_makeable(game, i - 1, j);
	check_if_map_is_makeable(game, i, j + 1);
	check_if_map_is_makeable(game, i, j - 1);
	return (found_exit);
}
