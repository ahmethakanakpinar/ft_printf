/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_text.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:12:28 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 16:12:28 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_print_char(t_print *p, int c)
{
	ft_put_char(p, c);
}

/* A NULL string is printed as (null), like glibc does. */
void	ft_print_string(t_print *p, char *s)
{
	if (s == NULL)
		s = "(null)";
	ft_put_str(p, s);
}
