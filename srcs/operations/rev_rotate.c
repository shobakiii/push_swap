/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:48 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:48 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rrot_stack(t_stack *s)
{
	t_node	*last;

	if (!s || s->size < 2)
		return ;
	last = s->bottom;
	s->bottom = last->prev;
	s->bottom->next = NULL;
	last->prev = NULL;
	last->next = s->top;
	s->top->prev = last;
	s->top = last;
}

void	rra(t_stack *a, t_bench *bench)
{
	if (!a || a->size < 2)
		return ;
	rrot_stack(a);
	write(1, "rra\n", 4);
	bench->rra++;
	bench->total_ops++;
}

void	rrb(t_stack *b, t_bench *bench)
{
	if (!b || b->size < 2)
		return ;
	rrot_stack(b);
	write(1, "rrb\n", 4);
	bench->rrb++;
	bench->total_ops++;
}

void	rrr(t_stack *a, t_stack *b, t_bench *bench)
{
	if ((!a || a->size < 2) && (!b || b->size < 2))
		return ;
	rrot_stack(a);
	rrot_stack(b);
	write(1, "rrr\n", 4);
	bench->rrr++;
	bench->total_ops++;
}
