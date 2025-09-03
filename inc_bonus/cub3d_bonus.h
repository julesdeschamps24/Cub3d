/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:51:47 by sacgarci          #+#    #+#             */
/*   Updated: 2025/09/03 18:53:10 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "libft.h"
# include "mlx.h"
# include "struct_bonus.h"
# include <math.h>
# include <stdbool.h>

void			detect_door(t_args *args);
int				mouse_handler(int button, int x, int y, t_args *args);
int				mouse_move(int x, int y, t_args *args);
void			move_player(t_args *args, char dir, float speed);
void			calc_player_dir(t_2_vectors *dir, float sin_res, float cos_res);
int				draw_minimap(t_args *args, int y);
void			draw_player(t_args *args);
t_args			*init_args(void);
void			draw_line(t_args *args, t_2_vectors start, t_2_vectors end,
					unsigned int color);
void			setup_game(t_args *args);
void			cast_ray(t_args *args, t_2_vectors map_tile, t_2_vectors step);
void			fill_projection_list(t_args *args, t_2_int_vectors coord,
					t_sprite_proj *list, int *list_size);
int				game_dispatch(t_args *args);
int				end_game(t_args *args);
void			draw_vert_line(t_args *args, t_3_vectors limits, float step,
					int texture_x);
void			raycasting(t_args *args);
int				draw_obj(t_args *args);
unsigned int	get_pixel_color(int x, int y, t_data *img);
long int		now_ms(void);
void			render_sprites(t_args *args);

#endif
