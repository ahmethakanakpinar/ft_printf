/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_number_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:46:01 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 16:36:07 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	put_digits(t_print *p, unsigned long n, char *base)
{
	unsigned long	len;

	len = ft_str_len(base);
	if (n >= len)
		put_digits(p, n / len, base);
	ft_put_char(p, base[n % len]);
}

void	ft_print_number(t_print *p, unsigned long n, char *prefix, char *base)
{
	int	digits;
	int	zeros;
	int	spaces;

	digits = ft_count_digits(n, ft_str_len(base));
	if (n == 0 && p->precision == 0)
		digits = 0;
	zeros = 0;
	if (p->precision > digits)
		zeros = p->precision - digits;
	else if (p->zero == 1 && p->minus == 0 && p->precision == -1)
		zeros = p->width - ft_str_len(prefix) - digits;
	spaces = p->width - ft_str_len(prefix) - zeros - digits;
	if (p->minus == 0)
		ft_put_chars(p, ' ', spaces);
	ft_put_str(p, prefix);
	ft_put_chars(p, '0', zeros);
	if (digits > 0)
		put_digits(p, n, base);
	if (p->minus == 1)
		ft_put_chars(p, ' ', spaces);
}

void	ft_print_signed(t_print *p, int n)
{
	long	nb;

	nb = n;
	if (nb < 0)
		ft_print_number(p, -nb, "-", DECIMAL);
	else if (p->plus == 1)
		ft_print_number(p, nb, "+", DECIMAL);
	else if (p->space == 1)
		ft_print_number(p, nb, " ", DECIMAL);
	else
		ft_print_number(p, nb, "", DECIMAL);
}

void	ft_print_hex(t_print *p, unsigned int n, char c)
{
	char	*base;
	char	*prefix;

	base = HEX_LOWER;
	prefix = "0x";
	if (c == 'X')
	{
		base = HEX_UPPER;
		prefix = "0X";
	}
	if (p->hash == 0 || n == 0)
		prefix = "";
	ft_print_number(p, n, prefix, base);
}

void	ft_print_pointer(t_print *p, void *ptr)
{
	if (ptr == NULL)
	{
		p->precision = -1;
		ft_print_string(p, "(nil)");
	}
	else if (p->plus == 1)
		ft_print_number(p, (unsigned long)ptr, "+0x", HEX_LOWER);
	else if (p->space == 1)
		ft_print_number(p, (unsigned long)ptr, " 0x", HEX_LOWER);
	else
		ft_print_number(p, (unsigned long)ptr, "0x", HEX_LOWER);
}
