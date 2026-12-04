/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:59:41 by oalqawas          #+#    #+#             */
/*   Updated: 2026/12/05 00:38:14 by oalqawas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char) s1[i] - (unsigned char) s2[i]);
}

int	parse_flag(char *arg, t_bench *bench)
{
	if (ft_strcmp(arg, "--simple") == 0)
		bench->req_strat = STRAT_SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		bench->req_strat = STRAT_MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		bench->req_strat = STRAT_COMPLEX;
	else if (ft_strcmp(arg, "--adaptive") == 0)
		bench->req_strat = STRAT_ADAPTIVE;
	else if (ft_strcmp(arg, "--bench") == 0)
		bench->enable = 1;
	else
		return (0);
	return (1);
}

int	ft_atol_check(const char *str, int *i, int *err)
{
	long	res;
	int		sign;

	res = 0;
	sign = 1;
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			sign = -1;
		(*i)++;
	}
	if (str[*i] < '0' || str[*i] > '9')
		return (*err = 1, 0);
	while (str[*i] >= '0' && str[*i] <= '9')
	{
		res = res * 10 + (str[*i] - '0');
		if ((sign == 1 && res > INT_MAX) || (sign == -1 && res < INT_MIN))
			return (*err = 1, 0);
		(*i)++;
	}
	if (str[*i] != '\0' && str[*i] != ' ' && (str[*i] < 9 || str[*i] > 13))
		return (*err = 1, 0);
	return ((int)(res * sign));
}
