/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_itoa.c										  :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/17 07:24:47 by judescha		  #+#	#+#			 */
/*   Updated: 2024/10/22 05:12:52 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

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

static char	*copy_str(char *str, int n, int j, int i)
{
	str[j] = '\0';
	if (n == -2147483648)
		str = "-2147483648";
	else if (n < 0)
	{
		str[i] = '-';
		n *= -1;
	}
	while (n != -2147483648)
	{
		if (n <= 9)
		{
			str[--j] = n + 48;
			n = -2147483648;
		}
		else if (n > 9)
		{
			str[--j] = (n % 10) + 48;
			n /= 10;
		}
	}
	return (str);
}

char	*ft_itoa(int n)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = size_need(n);
	if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	else
		str = (char *)malloc(sizeof(char) * (j + 1));
	if (!str)
		return (NULL);
	str = copy_str(str, n, j, i);
	return (str);
}
