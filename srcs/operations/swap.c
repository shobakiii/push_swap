/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:52 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:52 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_top(t_stack *s)
{
	int	tmp_val;
	int	tmp_idx;

	if (!s || s->size < 2)
		return ;
	tmp_val = s->top->value;
	tmp_idx = s->top->index;
	s->top->value = s->top->next->value;
	s->top->index = s->top->next->index;
	s->top->next->value = tmp_val;
	s->top->next->index = tmp_idx;
}

void	sa(t_stack *a, t_bench *bench)
{
	swap_top(a);
	write(1, "sa\n", 3);
	bench->sa++;
	bench->total_ops++;
}

void	sb(t_stack *b, t_bench *bench)
{
	swap_top(b);
	write(1, "sb\n", 3);
	bench->sb++;
	bench->total_ops++;
}

void	ss(t_stack *a, t_stack *b, t_bench *bench)
{
	swap_top(a);
	swap_top(b);
	write(1, "ss\n", 3);
	bench->ss++;
	bench->total_ops++;
}
