/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:51:47 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/21 10:44:03 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft.h"
# include "mlx.h"
# include "struct.h"
# include <math.h>
# include <stdbool.h>

void			move_player(t_args *args, int radius_from_up, int speed);
int				draw_minimap(t_args *args);
void			draw_player(t_args *args);
t_args			*init_args(void);
void			setup_game(t_args *args);
int				game_dispatch(t_args *args);
int				end_game(t_args *args);

#endif
