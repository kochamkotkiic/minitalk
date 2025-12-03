/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emurbane <emurbane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 11:49:38 by emurbane          #+#    #+#             */
/*   Updated: 2025/12/03 14:11:42 by emurbane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

/*
** Handler sygnałów.
** Używamy zmiennych statycznych, aby zachować stan między sygnałami
** bez używania zmiennych globalnych (co jest czystsze).
** ** SIGUSR1 = bit 1
** SIGUSR2 = bit 0
** ** Logika: Przesuwamy bit "1" o 'bit_index' pozycji w lewo i
** dodajemy do znaku.
*/
void	handle_signal(int sig, siginfo_t *info, void *context)
{
	static unsigned char	current_char = 0;
	static int				bit_index = 0;

	(void)context;
	(void)info;
	if (sig == SIGUSR1)
		current_char |= (1 << bit_index);
	bit_index++;
	if (bit_index == 8)
	{
		ft_printf("%c", current_char);
		bit_index = 0;
		current_char = 0;
	}
}

int	main(void)
{
	struct sigaction	sa;

	ft_printf("Server PID: %d\n", getpid());
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART | SA_SIGINFO;
	sa.sa_sigaction = handle_signal;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
	{
		ft_printf("Error: Failed to set SIGUSR1\n");
		return (1);
	}
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		ft_printf("Error: Failed to set SIGUSR2\n");
		return (1);
	}
	while (1)
		pause();
	return (0);
}
