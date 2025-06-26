/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_memmove.c									   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/08 20:12:26 by judescha		  #+#	#+#			 */
/*   Updated: 2024/10/22 05:34:20 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

static char	*ft_else(char *stockd, char *stocks, size_t i, size_t n)
{
	while (i < n)
	{
		stockd[i] = stocks[i];
		i++;
	}
	return (stockd);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;
	char	*stockd;
	char	*stocks;

	i = 0;
	stockd = dest;
	stocks = (char *)src;
	if (dest == NULL && src == NULL)
		return (NULL);
	if (stockd > stocks)
	{
		while (n > 0)
		{
			n--;
			stockd[n] = stocks[n];
		}
	}
	else
	{
		ft_else(stockd, stocks, i, n);
	}
	return (dest);
}
