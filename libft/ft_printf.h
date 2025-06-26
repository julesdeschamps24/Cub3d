/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_printf.h										:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/02/10 21:30:20 by judescha		  #+#	#+#			 */
/*   Updated: 2025/03/25 18:47:20 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "libft.h"

int	ft_printf(const char *input, ...);
int	ft_printf_err(const char *input, ...);
int	ft_printf_c(int c, int fd);
int	ft_printf_d_i(int d, int fd);
int	ft_printf_p(void *p, int fd);
int	ft_printf_s(char *s, int fd);
int	ft_printf_u(unsigned int u, int fd);
int	ft_printf_upper_x(unsigned int X, int fd);
int	ft_printf_x(unsigned int x, int fd);

#endif
