/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_number.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 17:57:19 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 17:58:07 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/* Writes n in the given base: first all the digits but the last one
** (recursively), then the last digit. */
void	ft_print_unsigned(t_print *p, unsigned long n, char *base)
{
	unsigned long	len;

	len = ft_str_len(base);
	if (n >= len)
		ft_print_unsigned(p, n / len, base);
	ft_put_char(p, base[n % len]);
}

/* The int is copied into a long, so that the opposite of INT_MIN fits. */
void	ft_print_signed(t_print *p, int n)
{
	long	nb;

	nb = n;
	if (nb < 0)
	{
		ft_put_char(p, '-');
		nb = -nb;
	}
	ft_print_unsigned(p, nb, DECIMAL);
}

/* An address is printed in lowercase hexadecimal after "0x".
** NULL is printed as (nil), like glibc does. */
void	ft_print_pointer(t_print *p, void *ptr)
{
	if (ptr == NULL)
		ft_put_str(p, "(nil)");
	else
	{
		ft_put_str(p, "0x");
		ft_print_unsigned(p, (unsigned long)ptr, HEX_LOWER);
	}
}
