/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:57:02 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:57:02 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_indices(t_stack *a)
{
	t_node	*i;
	t_node	*j;
	int		count;

	i = a->top;
	while (i)
	{
		count = 0;
		j = a->top;
		while (j)
		{
			if (j->value < i->value)
				count++;
			j = j->next;
		}
		i->index = count;
		i = i->next;
	}
}
