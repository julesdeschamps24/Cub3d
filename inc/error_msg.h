/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_msg.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 18:03:55 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/27 01:13:46 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_MSG_H
# define ERROR_MSG_H

# include <stdio.h>

# define ERROR_ARGS "Correct format : ./cub3D [map_name].cub\n"
# define ERR_EMPTY_MAP "Error : empty map\n"
# define ERR_MAP_TOO_BIG "Error : map exceeds 999 columns or lines\n"
# define ERR_FORMAT "Error : file is not a '.cub' extension\n"
# define ERR_REDEF "Error: Redefinition of a texture\n"
# define UNWN_ELEMS "Error: Unknown elements in map identifiers.\n"
# define ERR_NOT_CLOSED "Error : the map is not surrounded by walls\n"
# define ERR_TOO_MANY_PLAYERS "Error : there is more than one player\n"
# define ERR_NO_PLAYER "Error : there is no player on the map\n"
# define ERR_INVALID_ID "Error : the map contains an invalid symbol\n"
# define MISS_TEXTURE "Error : missing texture definition\n"
# define ERR_COLOR_RANGE "Error : color values must be between 0 and 255\n"
# define INPUT_PATTERN "Error : input pattern must be [0-255],[0-255],[0-255]\n"
# define ERR_DISPLAY "Error : there is a problem with the display\n"
# define NO_TEXT_DOOR "Error : door present in map but no texture definition\n"
# define NO_TEXT_ENT "Error : entity present in map but no texture definition\n"

int	error_return(char *err_msg, int status);
int	perror_return(char *file, int status);
int	freerror_return(void *ptr, int floor, char *err_msg, int status);

#endif
