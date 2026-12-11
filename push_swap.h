#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>

typedef struct s_stack
{
	int		*arr;
	ssize_t	cap;
	ssize_t	size;
	ssize_t	top;
}	t_stack;

typedef enum e_bool
{
	FALSE,
	TRUE
}	t_bool;

typedef struct s_op
{
	int	pa;
	int	pb;
	int	sa;
	int	sb;
	int	ss;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_op;

typedef struct s_data
{
	t_stack	a;
	t_stack	b;
	t_bool	print;
	t_op	operations;
	int		moves;
}	t_data;

enum e_mode
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	BENCH
};

typedef struct s_state
{
	enum e_mode	requested;
	enum e_mode	to_resolve_with;
	t_bool		benchmark;
	double		disorder;
}	t_state;

double	compute_disorder(t_stack *stack);
int		ft_strcmp(const char *s1, const char *s2);
void	error_exit(void);

ssize_t	parse_args(int argc, char **argv, t_state *state, int *out);
int		count_numbers(char **argv, int argc);
size_t	word_count(char const *s, char c);
char	**ft_split(char const *s, char c);
void	free_split(char **arr);

t_bool	init_stack(t_data *d, int *values, int n);
void	sort_stack(t_data *d, t_state *state);
void	free_stack(t_data *d);

void	print_bench(t_data *d, t_state *state);

void	sort_five(t_data *data);
void	ft_putnbr_fd(int nb, int fd);

int		idx(t_stack *stack, int i);
void	push(t_stack *stack, int val);
int		pop(t_stack *stack);
void	swap(t_stack *stack);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);

void	selection(t_data *d);
void	radix(t_data *d);
void	chunk(t_data *d);

void	emit_op(t_data *d, const char *name, int *counter, int len);

void	pa(t_data *d);
void	pb(t_data *d);
void	sa(t_data *d);
void	sb(t_data *d);
void	ss(t_data *d);
void	ra(t_data *d);
void	rb(t_data *d);
void	rr(t_data *d);
void	rra(t_data *d);
void	rrb(t_data *d);
void	rrr(t_data *d);

#endif
