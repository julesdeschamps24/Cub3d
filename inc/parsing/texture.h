/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 02:06:45 by judescha          #+#    #+#             */
/*   Updated: 2025/06/28 02:06:46 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEXTURE_H
# define TEXTURE_H

# include "libft.h"
# include "struct.h"
# include <fcntl.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>

int	cardinal_data(char *file, t_args *args, int j);
int	texture_parsing(char **file, t_args *args);
int	extract_all_cardinals(char *file, t_args *args);
int	extract_bound(t_args *args, char *file, char c);
int	go_to_bound_color(char *file, int i, char bound);

#endif
