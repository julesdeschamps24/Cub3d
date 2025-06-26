/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_sprintf.h									   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/27 04:08:10 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/04 21:14:15 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#ifndef FT_SPRINTF_H
# define FT_SPRINTF_H

# include <stdarg.h>
# include <stdbool.h>
# include <unistd.h>

int		sprintf_d_i(char *str, int d, int j);
int		sprintf_x(char *str, unsigned int x, int i);
int		sprintf_upper_x(char *str, unsigned int X, int i);
void	r_null(char *str, int j);
int		sprintf_s(char *str, char *s, int j);
int		ft_sprintf(char *str, const char *input, ...);
void	int_min(char *s, int i);
void	r_nil(char *str, int i);
int		sprintf_p(char *str, void *p, int i);
int		sprintf_u(char *s, unsigned int u, int i);

#endif
