/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_atol.c										  :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/15 02:50:01 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/24 23:30:37 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

long int	ft_atol(const char *nptr)
{
	long int	i;
	long int	sign;
	long int	nb;

	sign = 1;
	nb = 0;
	i = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		nb = (nb * 10) + (nptr[i] - '0');
		i++;
	}
	nb *= sign;
	return (nb);
}
