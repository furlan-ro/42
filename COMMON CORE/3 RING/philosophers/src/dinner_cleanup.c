/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 16:27:07 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/03 14:00:12 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	finish_dinner(t_dinner *dinner)
{
	destroy_all_locks(dinner);
	free(dinner->thinkers);
	free(dinner->utensils);
}
