/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 02:06:45 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 19:01:49 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEXTURE_BONUS_H
# define TEXTURE_BONUS_H

# include "libft.h"
# include "struct_bonus.h"
# include <fcntl.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>

int	extract_bound(t_args *args, char *file, int id);
int	extract_all_identifier(char *file, t_args *args);
int	texture_parsing(char **file, t_args *args);

#endif
