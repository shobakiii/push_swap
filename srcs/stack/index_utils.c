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