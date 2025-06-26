/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*													+:+ +:+		 +:+	 */
/*   By: adrouin <adrouin@student.42.fr>			+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/16 00:47:12 by judescha		  #+#	#+#			 */
/*   Updated: 2025/05/30 16:36:28 by adrouin          ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char *s1, char *s2)
{
	char	*tab;
	int		len_s1;
	int		len_s2;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	len_s1 = ft_strlen(s1);
	len_s2 = ft_strlen(s2);
	tab = ft_calloc(sizeof(char), (len_s1 + len_s2 + 1));
	if (!tab)
		return (NULL);
	ft_memcpy(tab, s1, len_s1);
	ft_memcpy(tab + len_s1, s2, len_s2);
	return (tab);
}

char	*ft_strjoin_with_size(char const *s1, size_t s1_len, char const *s2,
		size_t s2_len)
{
	char	*str;

	str = (char *)malloc(sizeof(char) * (s1_len + s2_len + 1));
	if (!str)
		return (NULL);
	ft_memcpy(str, s1, s1_len);
	ft_memcpy(str + s1_len, s2, s2_len + 1);
	return (str);
}
