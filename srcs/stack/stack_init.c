/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:57:04 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:57:04 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_node_back(t_stack *stack, int val)
{
	t_node	*node;

	node = (t_node *) malloc(sizeof(t_node));
	if (!node)
		return ;
	node->value = val;
	node->index = 0;
	node->next = NULL;
	node->prev = stack->bottom;
	if (stack->bottom)
		stack->bottom->next = node;
	else
		stack->top = node;
	stack->bottom = node;
	stack->size++;
}

void	free_stack(t_stack *stack)
{
	t_node	*curr;
	t_node	*tmp;

	if (!stack)
		return ;
	curr = stack->top;
	while (curr)
	{
		tmp = curr->next;
		free(curr);
		curr = tmp;
	}
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
}
