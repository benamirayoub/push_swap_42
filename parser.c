#include "push_swap.h"

t_bool	is_duplicate(int *array, int count, int new_val)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (array[i] == new_val)
			return (TRUE);
		i++;
	}
	return (FALSE);
}

t_bool	parse_int(const char *nptr, int *out)
{
	long	sum;
	long	sign;

	sum = 0;
	sign = 1;
	if (*nptr == '-')
	{
		sign = -1;
		nptr++;
	}
	else if (*nptr == '+')
		nptr++;
	if (*nptr == '\0')
		return (FALSE);
	while (*nptr >= '0' && *nptr <= '9')
	{
		sum = sum * 10 + sign * (*nptr - '0');
		if (sum > INT_MAX || sum < INT_MIN)
			return (FALSE);
		nptr++;
	}
	if (*nptr)
		return (FALSE);
	*out = (int) sum;
	return (TRUE);
}

void	free_split(char **argv)
{
	size_t	i;

	i = 0;
	if (!argv)
		return ;
	while (argv[i])
	{
		free(argv[i]);
		i++;
	}
	free(argv);
}

ssize_t	parse_arg_numbers(char *arg, int *out, size_t count)
{
	char	**split;
	int		num;
	size_t	j;

	split = ft_split(arg, ' ');
	if (split == NULL)
		return (-1);
	if (split[0] == NULL)
		return (free_split(split), (-1));
	j = 0;
	while (split[j] != NULL)
	{
		if (!parse_int(split[j], &num) || is_duplicate(out, count, num))
		{
			free_split(split);
			return (-1);
		}
		out[count] = num;
		count++;
		j++;
	}
	free_split(split);
	return (count);
}

ssize_t	parse_args(int argc, char **argv, t_state *state, int *out)
{
	int		i;
	ssize_t	count;

	i = 1;
	count = 0;
	while (i < argc)
	{
		if ((i == 1 || i == 2) && ft_strcmp(argv[i], "--simple") == 0)
			state->requested = SIMPLE;
		else if ((i == 1 || i == 2) && ft_strcmp(argv[i], "--medium") == 0)
			state->requested = MEDIUM;
		else if ((i == 1 || i == 2) && ft_strcmp(argv[i], "--complex") == 0)
			state->requested = COMPLEX;
		else if ((i == 1 || i == 2) && ft_strcmp(argv[i], "--adaptive") == 0)
			state->requested = ADAPTIVE;
		else if ((i == 1 || i == 2) && ft_strcmp(argv[i], "--bench") == 0)
			state->benchmark = TRUE;
		else
			count = parse_arg_numbers(argv[i], out, count);
		if (count == -1)
			return (-1);
		i++;
	}
	return (count);
}
