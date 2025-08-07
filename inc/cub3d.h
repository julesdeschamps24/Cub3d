/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:51:47 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/29 22:40:47 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft.h"
# include "mlx.h"
# include "struct.h"
# include <math.h>
# include <stdbool.h>

void 			draw_roof_and_floor(t_args *args);
void			move_player(t_args *args, char dir, float speed);
void			calc_player_dir(t_2_vectors *dir, float sin_res, float cos_res);
int				draw_minimap(t_args *args);
void			draw_player(t_args *args);
t_args			*init_args(void);
void			draw_line(t_args *args, t_2_vectors start, t_2_vectors end, unsigned int color);
void			setup_game(t_args *args);
int				game_dispatch(t_args *args);
int				end_game(t_args *args);
void 			draw_vert_line(t_args *args, t_3_vectors limits, unsigned int color);
void			raycasting(t_args *args);

#endif
