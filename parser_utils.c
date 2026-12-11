#include "push_swap.h"

size_t	word_count(char const *s, char c)
{
	size_t	count;
	size_t	i;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (!(s[i] == c) && (i == 0 || s[i - 1] == c))
			count++;
		i++;
	}
	return (count);
}

static char	*ft_strdup_till_sep(const char *src, char c)
{
	unsigned int	i;
	unsigned int	len;
	char			*buf;

	i = 0;
	len = 0;
	while (src[len] && src[len] != c)
		len++;
	buf = malloc(len + 1);
	if (!buf)
		return (NULL);
	while (src[i] && i < len)
	{
		buf[i] = src[i];
		i++;
	}
	buf[len] = '\0';
	return (buf);
}

static void	ft_free(char **arr, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static char	**fill_arr(char **p_arr, char const *s, char c)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] == c)
			i++;
		if (!s[i])
			break ;
		p_arr[j] = ft_strdup_till_sep(&s[i], c);
		if (!p_arr[j])
		{
			ft_free(p_arr, j);
			return (NULL);
		}
		j++;
		while (s[i] && s[i] != c)
			i++;
	}
	p_arr[j] = NULL;
	return (p_arr);
}

char	**ft_split(char const *s, char c)
{
	char	**p_arr;

	if (!s)
		return (NULL);
	p_arr = malloc((word_count(s, c) + 1) * sizeof(char *));
	if (p_arr == NULL)
		return (NULL);
	return (fill_arr(p_arr, s, c));
}
