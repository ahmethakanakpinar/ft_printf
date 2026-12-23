/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_text_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:46:01 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 09:49:34 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	ft_print_char(t_print *p, int c)
{
	if (p->minus == 0)
		ft_put_chars(p, ' ', p->width - 1);
	ft_put_char(p, c);
	if (p->minus == 1)
		ft_put_chars(p, ' ', p->width - 1);
}

void	ft_print_string(t_print *p, char *s)
{
	int	len;

	if (s == NULL)
		s = "(null)";
	len = ft_str_len(s);
	if (p->minus == 0)
		ft_put_chars(p, ' ', p->width - len);
	ft_put_str(p, s);
	if (p->minus == 1)
		ft_put_chars(p, ' ', p->width - len);
}
