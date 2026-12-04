/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:42 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:42 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_str_err(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	write(2, s, i);
}

static void	put_nbr_err(int n)
{
	char	c;

	if (n >= 10)
		put_nbr_err(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	put_lbl_nbr(char *lbl, int n)
{
	put_str_err(lbl);
	put_nbr_err(n);
}

static void	print_strat_line(t_bench *b)
{
	put_str_err("[bench] strategy: ");
	if (b->req_strat == STRAT_ADAPTIVE)
		put_str_err("Adaptive / ");
	else if (b->req_strat == STRAT_SIMPLE)
		put_str_err("Simple / ");
	else if (b->req_strat == STRAT_MEDIUM)
		put_str_err("Medium / ");
	else
		put_str_err("Complex / ");
	if (b->used_strat == STRAT_SIMPLE)
		put_str_err("O(n^2)\n");
	else if (b->used_strat == STRAT_MEDIUM)
		put_str_err("O(n√n)\n");
	else
		put_str_err("O(n log n)\n");
}

void	print_bench(double disorder, t_bench *b)
{
	int	pct;

	pct = (int)(disorder * 10000.0 + 0.5);
	put_lbl_nbr("[bench] disorder: ", pct / 100);
	put_str_err(".");
	put_nbr_err((pct % 100) / 10);
	put_nbr_err(pct % 10);
	put_str_err("%\n");
	print_strat_line(b);
	put_lbl_nbr("[bench] total_ops: ", b->total_ops);
	put_lbl_nbr("\n[bench] sa: ", b->sa);
	put_lbl_nbr(" sb: ", b->sb);
	put_lbl_nbr(" ss: ", b->ss);
	put_lbl_nbr(" pa: ", b->pa);
	put_lbl_nbr(" pb: ", b->pb);
	put_lbl_nbr("\n[bench] ra: ", b->ra);
	put_lbl_nbr(" rb: ", b->rb);
	put_lbl_nbr(" rr: ", b->rr);
	put_lbl_nbr(" rra: ", b->rra);
	put_lbl_nbr(" rrb: ", b->rrb);
	put_lbl_nbr(" rrr: ", b->rrr);
	put_str_err("\n");
}
