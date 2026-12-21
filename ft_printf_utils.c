/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:10:06 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 17:57:19 by aakpinar         ###   ########.fr       */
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
