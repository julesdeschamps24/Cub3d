/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 00:53:56 by sacgarci          #+#    #+#             */
/*   Updated: 2025/09/03 19:00:13 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_BONUS_H
# define PARSING_BONUS_H

# include "libft.h"
# include "struct_bonus.h"
# include <fcntl.h>
# include <stdbool.h>

int		parsing(char *file, t_args *args);
int		parse_map(t_args *args, char *file);
char	**map_splitter(char *file);
int		check_map(char **map, t_args *args);
int		is_map_part(char c, bool include_walls, bool include_player,
			bool include_content);
int		init_entities(void *mlx_ptr, t_entitie *entitie);

#endif
