/* ************************************************************************** */
/*																		   */
/*														:::	  ::::::::   */
/*   ft_printf_d_i.c									:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/28 01:46:13 by judescha		  #+#	#+#			 */
/*   Updated: 2025/03/26 09:49:17 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_printf.h"

static void	ft_putchar(int d, int fd)
{
	char	i;

	i = d + 48;
	write(fd, &i, 1);
}

static int	size_need(int n)
{
	int	i;

	i = 0;
	if (n == -2147483648)
		i = 11;
	while (n != -2147483648)
	{
		if (n < 0)
			n *= -1;
		else if (n <= 9)
			n = -2147483648;
		else
			n /= 10;
		i++;
	}
	return (i);
}

int	ft_printf_d_i(int d, int fd)
{
	int	i;

	i = size_need(d);
	if (d == -2147483648)
	{
		write(fd, "-2147483648", 11);
		return (i);
	}
	if (d < 0)
	{
		write(fd, "-", 1);
		d *= -1;
	}
	if (d <= 9)
		ft_putchar(d, fd);
	else
	{
		ft_printf_d_i((d / 10), fd);
		ft_printf_d_i((d % 10), fd);
	}
	return (i);
}
