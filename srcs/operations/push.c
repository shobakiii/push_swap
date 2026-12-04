/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:47 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:47 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_top(t_stack *dst, t_stack *src)
{
	t_node	*node;

	if (!src || src->size == 0)
		return ;
	node = src->top;
	src->top = node->next;
	if (src->top)
		src->top->prev = NULL;
	else
		src->bottom = NULL;
	src->size--;
	node->prev = NULL;
	node->next = dst->top;
	if (dst->top)
		dst->top->prev = node;
	else
		dst->bottom = node;
	dst->top = node;
	dst->size++;
}

void	pa(t_stack *a, t_stack *b, t_bench *bench)
{
	if (!b || b->size == 0)
		return ;
	push_top(a, b);
	write(1, "pa\n", 3);
	bench->pa++;
	bench->total_ops++;
}

void	pb(t_stack *a, t_stack *b, t_bench *bench)
{
	if (!a || a->size == 0)
		return ;
	push_top(b, a);
	write(1, "pb\n", 3);
	bench->pb++;
	bench->total_ops++;
}
