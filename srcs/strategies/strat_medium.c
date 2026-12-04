/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_medium.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:57:12 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:50 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_sqrt(int n)
{
	int	i;

	if (n <= 0)
		return (0);
	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}

static int	find_max_pos(t_stack *b)
{
	t_node	*curr;
	int		max_idx;
	int		max_pos;
	int		i;

	curr = b->top;
	max_idx = curr->index;
	max_pos = 0;
	i = 0;
	while (curr)
	{
		if (curr->index > max_idx)
		{
			max_idx = curr->index;
			max_pos = i;
		}
		curr = curr->next;
		i++;
	}
	return (max_pos);
}

void	sort_medium(t_stack *a, t_stack *b, t_bench *bench)
{
	int	i;
	int	chunk;
	int	max_pos;

	i = 0;
	chunk = ft_sqrt(a->size) + (a->size / 100) * 7;
	while (a->size > 0)
	{
		if (a->top->index <= i)
		{
			pb(a, b, bench);
			i++;
		}
		else if (a->top->index <= i + chunk)
		{
			pb(a, b, bench);
			rb(b, bench);
			i++;
		}
		else
			ra(a, bench);
	}
	while (b->size > 0)
	{
		max_pos = find_max_pos(b);
		if (max_pos <= b->size / 2)
		{
			while (max_pos-- > 0)
				rb(b, bench);
		}
		else
		{
			while (max_pos++ < b->size)
				rrb(b, bench);
		}
		pa(a, b, bench);
	}
}
