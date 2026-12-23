/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:46:01 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 09:49:34 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	ft_put_char(t_print *p, char c)
{
	if (write(1, &c, 1) == 1)
		p->count++;
	else
		p->error = 1;
}

void	ft_put_chars(t_print *p, char c, int n)
{
	while (n > 0)
	{
		ft_put_char(p, c);
		n--;
	}
}

void	ft_put_str(t_print *p, char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		ft_put_char(p, s[i]);
		i++;
	}
}

int	ft_str_len(char *s)
{
	int	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

int	ft_count_digits(unsigned long n, int base_len)
{
	int	digits;

	digits = 1;
	while (n >= (unsigned long)base_len)
	{
		n = n / base_len;
		digits++;
	}
	return (digits);
}
