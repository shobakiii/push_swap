/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:54 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:54 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef enum e_strat
{
	STRAT_ADAPTIVE = 0,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strat;

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

typedef struct s_bench
{
	int		enable;
	t_strat	req_strat;
	t_strat	used_strat;
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
	int		total_ops;
}	t_bench;

void	sa(t_stack *a, t_bench *bench);
void	sb(t_stack *b, t_bench *bench);
void	ss(t_stack *a, t_stack *b, t_bench *bench);
void	pa(t_stack *a, t_stack *b, t_bench *bench);
void	pb(t_stack *a, t_stack *b, t_bench *bench);
void	ra(t_stack *a, t_bench *bench);
void	rb(t_stack *b, t_bench *bench);
void	rr(t_stack *a, t_stack *b, t_bench *bench);
void	rra(t_stack *a, t_bench *bench);
void	rrb(t_stack *b, t_bench *bench);
void	rrr(t_stack *a, t_stack *b, t_bench *bench);

int		parse_args(int argc, char **argv, t_stack *a, t_bench *bench);
int		parse_flag(char *arg, t_bench *bench);
int		ft_atol_check(const char *str, int *i, int *err);
int		has_duplicate(t_stack *a, int val);
int		is_sorted(t_stack *a);
void	push_node_back(t_stack *stack, int val);
void	free_stack(t_stack *stack);
void	assign_indices(t_stack *a);

double	compute_disorder(t_stack *a);
void	print_bench(double disorder, t_bench *b);
void	sort_simple(t_stack *a, t_stack *b, t_bench *bench);
void	sort_medium(t_stack *a, t_stack *b, t_bench *bench);
void	sort_complex(t_stack *a, t_stack *b, t_bench *bench);
void	run_adaptive(t_stack *a, t_stack *b, t_bench *bench, double disorder);
int		find_min_pos(t_stack *a);
#endif
