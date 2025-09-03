/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_manager_bonus.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 11:08:29 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 18:58:42 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MLX_MANAGER_BONUS_H
# define MLX_MANAGER_BONUS_H

# include "struct_bonus.h"

int				mlx_initialisation(t_args *args, int i);
void			pixel_put_custom(int x, int y, t_data *img, int color);
unsigned int	get_pixel_color(int x, int y, t_data *img);
int				update_keys(t_args *args);
int				key_release(int keycode, t_args *args);
int				key_press(int keycode, t_args *args);
int				process_keys(int keycode, t_args *args);

#endif
