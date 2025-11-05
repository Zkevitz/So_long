/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:34:37 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:34:39 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <fcntl.h>
# include "get_next_line.h"
# include "mlx.h"
# include <unistd.h>

typedef struct s_data {
	void	*mlx;
	void	*mlx_win;
	int		fd;
	int		player_pos_x;
	int		player_pos_y;
	int		i;
	int		j;
	int		map_len;
	int		count_player;
	int		player_mouv;
	int		coins;
	int		count_player_collectible;
	int		count_collectible;
	int		count_collectible_cpy;
	int		count_exit;
	int		exit_pos_y;
	int		exit_pos_x;
	int		*collectible_pos_y;
	int		*collectible_pos_x;
	char	*map;
	char	*map_cpy;
	char	**full_map;
	char	**full_map2;

	void	*player;
	void	*wall;
	void	*collectible;
	void	*background;
	void	*exit;
}	t_data;

void	*ft_memset(void *b, int c, size_t len);
void	init_window(t_data *game);
void	init_image(t_data *game);
void	init_map(t_data *game, char *map);
void	place_player(t_data *game, int i, int j);
void	place_collectible(t_data *game, int i, int j);
void	place_exit(t_data *game, int i, int j);
void	place_wall(t_data *game, int i, int j);
char	*ft_itoa(int n);
void	count_object(t_data *game, char *map);
int		check_object_pos(t_data *game, int *pos_x, int *pos_y);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_strdup(const char *s);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
char	**ft_split(char const *s, char c);
void	data_to_hud(t_data *game);
void	check_map(t_data *game, int i, int j);
int		check_if_map_is_close(t_data *game);
void	put_index_to_0(t_data *game);
int		check_if_map_is_rectangular(t_data *game);
int		check_if_map_is_makeable(t_data *game, int i, int j);
int		move(int keycode, t_data *game);
int		check_if_player_win(t_data *game, int i, int j);
void	init_player(t_data *game, int i, int j);
void	init_exit(t_data *game, int i, int j);
int		exit_game(t_data *game, char *msg, unsigned int i);
void	*free_full_map(t_data *game, char **p1, char **p2);
void	*free_and_destroy_image(t_data *game);
void	ft_putstr_fd(char *s, int fd);
int		check_if_map_close2(t_data *game, int i, int j);
int		leave_game(t_data *game);
int		is_ber_file(const char *argv);
char	*ft_strrchr(const char *str, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int		check_allowed_char(t_data *game);
void	mem_collectible(t_data *game);

#endif
