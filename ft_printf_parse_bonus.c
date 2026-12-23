/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:47:16 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 09:47:16 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	parse_flags(t_print *p, const char *format)
{
	int	i;

	i = 0;
	while (format[i] == '-' || format[i] == '0' || format[i] == '#'
		|| format[i] == ' ' || format[i] == '+')
	{
		if (format[i] == '-')
			p->minus = 1;
		else if (format[i] == '0')
			p->zero = 1;
		else if (format[i] == '#')
			p->hash = 1;
		else if (format[i] == ' ')
			p->space = 1;
		else
			p->plus = 1;
		i++;
	}
	return (i);
}

static int	parse_number(const char *format, int *number)
{
	int	i;

	i = 0;
	*number = 0;
	while (format[i] >= '0' && format[i] <= '9')
	{
		*number = *number * 10 + (format[i] - '0');
		i++;
	}
	return (i);
}

int	ft_parse_format(t_print *p, const char *format)
{
	int	i;

	p->minus = 0;
	p->zero = 0;
	p->hash = 0;
	p->space = 0;
	p->plus = 0;
	p->precision = -1;
	i = parse_flags(p, format);
	i += parse_number(format + i, &p->width);
	if (format[i] == '.')
	{
		i++;
		i += parse_number(format + i, &p->precision);
	}
	return (i);
}
