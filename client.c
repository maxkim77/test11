#include "minitalk.h"

static int	is_valid_pid(pid_t pid)
{
	if (pid <= 0)
		return (0);
	if (kill(pid, 0) < 0)
		return (0);
	return (1);
}

int	main(int ac, char **av)
{
	pid_t	server_pid;

	if (ac != 3)
	{
		ft_putstr_fd("usage: ./client <server_pid> <string>\n", STDOUT_FILENO);
		return (1);
	}
	server_pid = (pid_t)ft_atoi(av[1]);
	if (!is_valid_pid(server_pid))
	{
		ft_putstr_fd("error: invalid PID\n", STDOUT_FILENO);
		return (1);
	}
	send_string(server_pid, av[2]);
	return (0);
}
