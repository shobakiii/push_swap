/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:51 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:51 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rot_stack(t_stack *s)
{
	t_node	*first;

	if (!s || s->size < 2)
		return ;
	first = s->top;
	s->top = first->next;
	s->top->prev = NULL;
	first->next = NULL;
	first->prev = s->bottom;
	s->bottom->next = first;
	s->bottom = first;
}

void	ra(t_stack *a, t_bench *bench)
{
	if (!a || a->size < 2)
		return ;
	rot_stack(a);
	write(1, "ra\n", 3);
	bench->ra++;
	bench->total_ops++;
}

void	rb(t_stack *b, t_bench *bench)
{
	if (!b || b->size < 2)
		return ;
	rot_stack(b);
	write(1, "rb\n", 3);
	bench->rb++;
	bench->total_ops++;
}

void	rr(t_stack *a, t_stack *b, t_bench *bench)
{
	if ((!a || a->size < 2) && (!b || b->size < 2))
		return ;
	rot_stack(a);
	rot_stack(b);
	write(1, "rr\n", 3);
	bench->rr++;
	bench->total_ops++;
}
