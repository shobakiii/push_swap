#include "push_swap.h"

int	is_sorted(t_stack *a)
{
	t_node	*curr;

	if (!a || a->size < 2)
		return (1);
	curr = a->top;
	while (curr->next)
	{
		if (curr->value > curr->next->value)
			return (0);
		curr = curr->next;
	}
	return (1);
}

int	has_duplicate(t_stack *a, int val)
{
	t_node	*curr;

	curr = a->top;
	while (curr)
	{
		if (curr->value == val)
			return (1);
		curr = curr->next;
	}
	return (0);
}