/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_text_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:46:01 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 09:46:01 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	ft_print_char(t_print *p, int c)
{
	ft_put_char(p, c);
}

void	ft_print_string(t_print *p, char *s)
{
	if (s == NULL)
		s = "(null)";
	ft_put_str(p, s);
}
