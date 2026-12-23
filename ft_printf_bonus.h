/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:46:01 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/23 09:49:34 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <stdarg.h>
# include <unistd.h>

# define DECIMAL "0123456789"
# define HEX_LOWER "0123456789abcdef"
# define HEX_UPPER "0123456789ABCDEF"

typedef struct s_print
{
	va_list	args;
	int		count;
	int		error;
	int		minus;
	int		zero;
	int		hash;
	int		space;
	int		plus;
	int		width;
	int		precision;
}	t_print;

int		ft_printf(const char *format, ...);

int		ft_parse_format(t_print *p, const char *format);

void	ft_print_char(t_print *p, int c);
void	ft_print_string(t_print *p, char *s);

void	ft_print_number(t_print *p, unsigned long n, char *prefix, char *base);
void	ft_print_signed(t_print *p, int n);
void	ft_print_hex(t_print *p, unsigned int n, char c);
void	ft_print_pointer(t_print *p, void *ptr);

void	ft_put_char(t_print *p, char c);
void	ft_put_chars(t_print *p, char c, int n);
void	ft_put_str(t_print *p, char *s);
int		ft_str_len(char *s);
int		ft_count_digits(unsigned long n, int base_len);

#endif
