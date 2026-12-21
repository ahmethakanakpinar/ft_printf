/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:10:06 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 16:10:06 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/* Every character is written here, so the count and the error
** are kept up to date in one single place. */
void	ft_put_char(t_print *p, char c)
{
	if (write(1, &c, 1) == 1)
		p->count++;
	else
		p->error = 1;
}
