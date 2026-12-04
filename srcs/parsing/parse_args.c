/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:56:32 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/04 23:56:36 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

static int	parse_token_str(char *str, t_stack *a)
{
	int	i;
	int	val;
	int	err;
	int	found;

	i = 0;
	found = 0;
	while (str[i])
	{
		while (is_space(str[i]))
			i++;
		if (!str[i])
			break ;
		err = 0;
		val = ft_atol_check(str, &i, &err);
		if (err || has_duplicate(a, val))
			return (0);
		push_node_back(a, val);
		found = 1;
	}
	return (found);
}

int	parse_args(int argc, char **argv, t_stack *a, t_bench *bench)
{
	int	k;

	k = 1;
	while (k < argc)
	{
		if (argv[k][0] == '-' && argv[k][1] == '-')
		{
			if (!parse_flag(argv[k], bench))
				return (0);
		}
		else if (!parse_token_str(argv[k], a))
			return (0);
		k++;
	}
	return (1);
}
