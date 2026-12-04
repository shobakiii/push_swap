/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:57:14 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/05 00:42:23 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	execute_sort(t_stack *a, t_stack *b, t_bench *bench, double dis)
{
	bench->used_strat = bench->req_strat;
	if (bench->req_strat == STRAT_SIMPLE)
		sort_simple(a, b, bench);
	else if (bench->req_strat == STRAT_MEDIUM)
		sort_medium(a, b, bench);
	else if (bench->req_strat == STRAT_COMPLEX)
		sort_complex(a, b, bench);
	else
		run_adaptive(a, b, bench, dis);
}

static void	init_stacks_bench(t_stack *a, t_stack *b, t_bench *bench)
{
	*a = (t_stack)
	{
		NULL, NULL, 0
	};
	*b = (t_stack)
	{
		NULL, NULL, 0
	};
	*bench = (t_bench)
	{
		0
	};
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	t_bench	bench;
	double	disorder;

	if (argc < 2)
		return (0);
	init_stacks_bench(&a, &b, &bench);
	if (!parse_args(argc, argv, &a, &bench))
		return (write(2, "Error\n", 6), free_stack(&a), 1);
	if (a.size == 0 || is_sorted(&a))
		return (free_stack(&a), 0);
	assign_indices(&a);
	disorder = compute_disorder(&a);
	execute_sort(&a, &b, &bench, disorder);
	if (bench.enable)
		print_bench(disorder, &bench);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
