/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   banner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:09:40 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/11 15:09:40 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static const char	*banner_row(int i)
{
	if (i == 0)
		return ("███╗   ███╗██╗███╗   ██╗██╗████████╗ █████╗ ██╗     ██╗  ██╗");
	if (i == 1)
		return ("████╗ ████║██║████╗  ██║██║╚══██╔══╝██╔══██╗██║     ██║ ██╔╝");
	if (i == 2)
		return ("██╔████╔██║██║██╔██╗ ██║██║   ██║   ███████║██║     █████╔╝");
	if (i == 3)
		return ("██║╚██╔╝██║██║██║╚██╗██║██║   ██║   ██╔══██║██║     ██╔═██╗");
	if (i == 4)
		return ("██║ ╚═╝ ██║██║██║ ╚████║██║   ██║   ██║  ██║███████╗██║  ██╗");
	return ("╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝   ╚═╝   ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝");
}

static const char	*banner_color(int i)
{
	if (i == 0)
		return ("\033[1;38;5;218m");
	if (i == 1)
		return ("\033[1;38;5;212m");
	if (i == 2)
		return ("\033[1;38;5;206m");
	if (i == 3)
		return ("\033[1;38;5;170m");
	if (i == 4)
		return ("\033[1;38;5;134m");
	return ("\033[1;38;5;98m");
}

static void	type_line(const char *s, const char *color, int delay)
{
	size_t	len;

	len = 0;
	while (color[len])
		len++;
	write(STDOUT_FILENO, "  ", 2);
	write(STDOUT_FILENO, color, len);
	while (*s)
	{
		len = 1;
		while ((s[len] & 0xC0) == 0x80)
			len++;
		write(STDOUT_FILENO, s, len);
		s += len;
		usleep(delay);
	}
	write(STDOUT_FILENO, "\033[0m\n", 5);
}

void	print_banner(pid_t pid)
{
	int	i;

	write(STDOUT_FILENO, "\n", 1);
	i = 0;
	while (i < 6)
	{
		type_line(banner_row(i), banner_color(i), 2500);
		i++;
	}
	write(STDOUT_FILENO, "\n", 1);
	type_line("text over UNIX signals · SIGUSR1 = 1, SIGUSR2 = 0",
		"\033[2;37m", 12000);
	write(STDOUT_FILENO, "\n  \033[38;5;212m●\033[0m", 21);
	write(STDOUT_FILENO, " server pid \033[1;37m", 19);
	ft_printf("%d", pid);
	write(STDOUT_FILENO, "\033[0;2;37m · waiting for a client\033[0m\n\n", 39);
}
