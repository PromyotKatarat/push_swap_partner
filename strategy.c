/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 23:52:08 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//	if the strategy is not selected, always use the thresholds.
t_strategy	select_strategy(t_strategy strategy, t_disorder *disorder)
{
	if (strategy != ADAPTIVE)
		return (strategy);
	if (disorder->total_pairs == 0 || disorder->mistakes
		* 5 < disorder->total_pairs)
		return (SIMPLE);
	if (disorder->mistakes * 2 < disorder->total_pairs)
		return (MEDIUM);
	return (COMPLEX);
}
