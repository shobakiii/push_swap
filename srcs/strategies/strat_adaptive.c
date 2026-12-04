/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_adaptive.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:57:11 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:57:11 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_adaptive(t_stack *a, t_stack *b, t_bench *bench, double disorder)
{
	if (disorder < 0.2)
	{
		bench->used_strat = STRAT_SIMPLE;
		sort_simple(a, b, bench);
	}
	else if (disorder < 0.5)
	{
		bench->used_strat = STRAT_MEDIUM;
		sort_medium(a, b, bench);
	}
	else
	{
		bench->used_strat = STRAT_COMPLEX;
		sort_complex(a, b, bench);
	}
}
