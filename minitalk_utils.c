#include "minitalk.h"

void	setup_sigactions(void (*handler)(int, siginfo_t *, void *))
{
	struct sigaction	act;

	sigemptyset(&act.sa_mask);
	act.sa_sigaction = handler;
	act.sa_flags = SA_SIGINFO | SA_RESTART;
	if (sigaction(SIGUSR1, &act, NULL) < 0)
		exit(EXIT_FAILURE);
	if (sigaction(SIGUSR2, &act, NULL) < 0)
		exit(EXIT_FAILURE);
}

void	send_byte(pid_t server_pid, unsigned char byte)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		if ((byte >> bit) & 1)
		{
			if (kill(server_pid, SIGUSR2) < 0)
				exit(EXIT_FAILURE);
		}
		else
		{
			if (kill(server_pid, SIGUSR1) < 0)
				exit(EXIT_FAILURE);
		}
		usleep(WAIT_US);
		bit--;
	}
}

void	send_string(pid_t server_pid, const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		send_byte(server_pid, (unsigned char)s[i]);
		i++;
	}
	send_byte(server_pid, '\0');
}
