/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:46:01 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 09:47:16 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	print_conversion(t_print *p, char c)
{
	if (c == 'c')
		ft_print_char(p, va_arg(p->args, int));
	else if (c == 's')
		ft_print_string(p, va_arg(p->args, char *));
	else if (c == 'p')
		ft_print_pointer(p, va_arg(p->args, void *));
	else if (c == 'd' || c == 'i')
		ft_print_signed(p, va_arg(p->args, int));
	else if (c == 'u')
		ft_print_unsigned(p, va_arg(p->args, unsigned int), DECIMAL);
	else if (c == 'x')
		ft_print_unsigned(p, va_arg(p->args, unsigned int), HEX_LOWER);
	else if (c == 'X')
		ft_print_unsigned(p, va_arg(p->args, unsigned int), HEX_UPPER);
	else if (c == '%')
		ft_put_char(p, '%');
	else
		return (0);
	return (1);
}

static int	convert(t_print *p, const char *format)
{
	int	i;
	int	j;

	i = ft_parse_format(p, format);
	if (format[i] == '\0')
	{
		p->error = 1;
		return (i);
	}
	if (print_conversion(p, format[i]) == 0)
	{
		ft_put_char(p, '%');
		j = 0;
		while (j <= i)
		{
			ft_put_char(p, format[j]);
			j++;
		}
	}
	return (i + 1);
}

int	ft_printf(const char *format, ...)
{
	t_print	p;
	int		i;

	if (format == NULL)
		return (-1);
	p.count = 0;
	p.error = 0;
	va_start(p.args, format);
	i = 0;
	while (format[i] != '\0' && p.error == 0)
	{
		if (format[i] == '%')
			i += 1 + convert(&p, format + i + 1);
		else
		{
			ft_put_char(&p, format[i]);
			i++;
		}
	}
	va_end(p.args);
	if (p.error == 1)
		return (-1);
	return (p.count);
}
