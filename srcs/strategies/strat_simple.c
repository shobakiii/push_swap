/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_simple.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:57:13 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:57:13 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_min_pos(t_stack *a)
{
	t_node	*curr;
	int		min_val;
	int		min_pos;
	int		i;

	curr = a->top;
	min_val = curr->value;
	min_pos = 0;
	i = 0;
	while (curr)
	{
		if (curr->value < min_val)
		{
			min_val = curr->value;
			min_pos = i;
		}
		curr = curr->next;
		i++;
	}
	return (min_pos);
}

void	sort_simple(t_stack *a, t_stack *b, t_bench *bench)
{
	int	min_pos;

	while (a->size > 0 && !is_sorted(a))
	{
		min_pos = find_min_pos(a);
		if (min_pos <= a->size / 2)
		{
			while (min_pos-- > 0)
				ra(a, bench);
		}
		else
		{
			while (min_pos++ < a->size)
				rra(a, bench);
		}
		pb(a, b, bench);
	}
	while (b->size > 0)
		pa(a, b, bench);
}
