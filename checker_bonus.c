/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 10:30:00 by pkatarat          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "push_swap.h"

static int	next_char(char *c)
{
	static char	buf[4096];
	static int	len;
	static int	pos;

	if (pos >= len)
	{
		len = read(0, buf, sizeof(buf));
		pos = 0;
		if (len <= 0)
			return (len);
	}
	*c = buf[pos++];
	return (1);
}

static int	read_line(char *line, int max)
{
	int		len;
	int		ret;
	char	c;

	ret = next_char(&c);
	if (ret <= 0)
		return (ret);
	len = 0;
	while (ret > 0 && c != '\n')
	{
		if (len < max - 1)
			line[len] = c;
		len++;
		ret = next_char(&c);
	}
	if (ret < 0)
		return (-1);
	if (len >= max)
		len = max - 1;
	line[len] = '\0';
	return (1);
}

static int	exec_op(t_state *s, char *op)
{
	if (ft_strncmp(op, "sa", 3) == 0 || ft_strncmp(op, "ss", 3) == 0)
		stack_swap(&s->a);
	if (ft_strncmp(op, "sb", 3) == 0 || ft_strncmp(op, "ss", 3) == 0)
		stack_swap(&s->b);
	if (ft_strncmp(op, "pa", 3) == 0)
		stack_push(&s->a, &s->b);
	else if (ft_strncmp(op, "pb", 3) == 0)
		stack_push(&s->b, &s->a);
	if (ft_strncmp(op, "ra", 3) == 0 || ft_strncmp(op, "rr", 3) == 0)
		stack_rotate(&s->a);
	if (ft_strncmp(op, "rb", 3) == 0 || ft_strncmp(op, "rr", 3) == 0)
		stack_rotate(&s->b);
	if (ft_strncmp(op, "rra", 4) == 0 || ft_strncmp(op, "rrr", 4) == 0)
		stack_reverse(&s->a);
	if (ft_strncmp(op, "rrb", 4) == 0 || ft_strncmp(op, "rrr", 4) == 0)
		stack_reverse(&s->b);
	if (ft_strncmp(op, "sa", 3) == 0 || ft_strncmp(op, "sb", 3) == 0
		|| ft_strncmp(op, "ss", 3) == 0 || ft_strncmp(op, "pa", 3) == 0
		|| ft_strncmp(op, "pb", 3) == 0 || ft_strncmp(op, "ra", 3) == 0
		|| ft_strncmp(op, "rb", 3) == 0 || ft_strncmp(op, "rr", 3) == 0
		|| ft_strncmp(op, "rra", 4) == 0 || ft_strncmp(op, "rrb", 4) == 0
		|| ft_strncmp(op, "rrr", 4) == 0)
		return (1);
	return (0);
}

static int	run_checker(t_state *s, int argc, char **argv)
{
	char	line[8];
	int		ret;
	int		i;

	i = 0;
	while (++i < argc)
		if (ft_strncmp(argv[i], "--", 2) == 0)
			return (-1);
	ret = parse_args(argc, argv, s);
	if (ret <= 0)
		return (ret);
	ret = read_line(line, sizeof(line));
	while (ret > 0)
	{
		if (!exec_op(s, line))
			return (-1);
		ret = read_line(line, sizeof(line));
	}
	if (ret < 0)
		return (-1);
	if (stack_is_sorted(s->a) && !s->b)
		ft_putendl_fd("OK", 1);
	else
		ft_putendl_fd("KO", 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_state	state;
	int		ret;

	if (argc < 2)
		return (0);
	state.a = NULL;
	state.b = NULL;
	ret = run_checker(&state, argc, argv);
	free_stack(&state.a);
	free_stack(&state.b);
	if (ret == -1)
	{
		ft_putendl_fd("Error", 2);
		return (1);
	}
	return (0);
}
