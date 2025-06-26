/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_split_space.c								   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/03/25 18:45:56 by judescha		  #+#	#+#			 */
/*   Updated: 2025/03/25 18:45:57 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

static size_t	count_word(char const *s)
{
	size_t	i;
	size_t	in_word;
	size_t	words;

	i = 0;
	in_word = 0;
	words = 0;
	while (s[i])
	{
		if (!ft_isspace(s[i]))
		{
			if (in_word == 0)
			{
				words++;
				in_word = 1;
			}
		}
		else
		{
			if (ft_isspace(s[i]))
				in_word = 0;
		}
		i++;
	}
	return (words);
}

static size_t	count_this_word(char *str)
{
	size_t	i;

	i = 0;
	while (str[i] && !ft_isspace(str[i]))
		i++;
	return (i);
}

static char	*take_this_word(char *str, size_t *start)
{
	size_t	len;
	char	*s;

	len = count_this_word(str + *start);
	s = (char *)malloc(sizeof(char) * (len + 1));
	if (!s)
		return (NULL);
	ft_strlcpy(s, str + *start, len + 1);
	s[len] = '\0';
	*start += len;
	return (s);
}

static char	**malloc_strings(char **strs, size_t words, const char *s)
{
	size_t	i;
	size_t	start;
	char	*str;

	str = (char *)s;
	i = 0;
	start = 0;
	while (i < words)
	{
		while (str[start] && ft_isspace(str[start]))
			start++;
		strs[i] = take_this_word(str, &start);
		if (!strs[i])
		{
			while (i > 0)
				free(strs[--i]);
			free(strs);
			return (NULL);
		}
		i++;
	}
	strs[i] = NULL;
	return (strs);
}

char	**ft_split_space(char const *s)
{
	char	**strs;
	size_t	words;

	words = (count_word(s));
	strs = (char **)malloc(sizeof(char *) * (words + 1));
	if (!strs)
		return (NULL);
	return (malloc_strings(strs, words, s));
}
