#include "push_swap.h"

void	sort_complex(t_stack *a, t_stack *b, t_bench *bench)
{
	int	max_bits;
	int	size;
	int	bit;
	int	i;

	size = a->size;
	max_bits = 0;
	while (((size - 1) >> max_bits) > 0)
		max_bits++;
	bit = 0;
	while (bit < max_bits)
	{
		i = 0;
		while (i < size)
		{
			if (((a->top->index >> bit) & 1) == 1)
				ra(a, bench);
			else
				pb(a, b, bench);
			i++;
		}
		while (b->size > 0)
			pa(a, b, bench);
		bit++;
	}
}