/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_utils3.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/13 13:14:25 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/13 13:14:27 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

void	init_exit(t_data *game, int i, int j)
{
	game->count_exit++;
	game->exit_pos_x = j;
	game->exit_pos_y = i;
	if (game->count_exit > 1)
		exit_game(game, "error il y a trop d'exit sur la map\n", 1);
}

void	init_player(t_data *game, int i, int j)
{
	game->count_player++;
	game->player_pos_x = j;
	game->player_pos_y = i;
	if (game->count_player > 1)
		exit_game(game, "error il y a trop de player sur la map\n", 1);
}

int	leave_game(t_data *game)
{
	exit_game(game, "bye bye\n", 0);
	return (0);
}

int	is_ber_file(const char *argv)
{
	char	*string;

	string = ft_strrchr(argv, '.');
	if (string)
	{
		if (ft_strncmp(string, ".ber", 4) == 0)
			return (0); 
	}
	ft_putstr_fd("erreur ne prend en parametre que des fichier .ber\n", 1);
	exit(1);
}

char	*ft_strrchr(const char *str, int c)
{
	int		i;
	char	*ptr;

	i = 0;
	ptr = (char *)str;
	while (ptr[i] != '\0')
		i++;
	while (i >= 0)
	{
		if (ptr[i] == (char)c)
			return (&ptr[i]);
		else
			i--;
	}
	return (NULL);
}
