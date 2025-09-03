/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_bonus.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 01:42:31 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 18:58:03 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FREE_BONUS_H
# define FREE_BONUS_H

# include "struct_bonus.h"

void	free_args(t_args *args);
void	destroy_images(t_args *args);
void	destroy_mlx_pointers(t_args *args);
void	destroy_entitie_img(void *mlx_ptr, t_entitie *ent);

#endif
