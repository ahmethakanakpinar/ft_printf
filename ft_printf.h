/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:10:06 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 17:58:07 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

# define DECIMAL "0123456789"
# define HEX_LOWER "0123456789abcdef"
# define HEX_UPPER "0123456789ABCDEF"

/* State shared by all the functions of one ft_printf call. */
typedef struct s_print
{
	va_list	args;
	int		count;
	int		error;
}	t_print;

int		ft_printf(const char *format, ...);

/* ft_printf_text.c */
void	ft_print_char(t_print *p, int c);
void	ft_print_string(t_print *p, char *s);

/* ft_printf_number.c */
void	ft_print_unsigned(t_print *p, unsigned long n, char *base);
void	ft_print_signed(t_print *p, int n);
void	ft_print_pointer(t_print *p, void *ptr);

/* ft_printf_utils.c */
void	ft_put_char(t_print *p, char c);
void	ft_put_str(t_print *p, char *s);
int		ft_str_len(char *s);

#endif
