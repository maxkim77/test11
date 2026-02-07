#include "minitalk.h"

static void	reset_state(unsigned char *c, int *bit)
{
	*c = 0;
	*bit = 0;
}

/*
 * Mandatory 목표:
 * - SIGUSR1/2로 비트(0/1) 전송
 * - 서버는 8비트 모이면 즉시 write
 * - '\0' 포함해서 받으며, '\0'도 출력됨(널은 화면에 안 보임)
 *
 * 여러 client "in a row" 대응:
 * - 다른 PID가 오면 상태 리셋(섞여서 동시에 오면 원래 신호통신 특성상 깨질 수 있음)
 */
static void	server_handler(int sig, siginfo_t *info, void *context)
{
	static unsigned char	c;
	static int				bit;
	static pid_t			cur_pid;

	(void)context;
	if (cur_pid != info->si_pid)
	{
		cur_pid = info->si_pid;
		reset_state(&c, &bit);
	}
	if (sig == SIGUSR2)
		c |= (1 << (7 - bit));
	bit++;
	if (bit == 8)
	{
		write(STDOUT_FILENO, &c, 1);
		reset_state(&c, &bit);
	}
}

int	main(void)
{
	ft_putstr_fd("server PID: ", STDOUT_FILENO);
	ft_putnbr_fd(getpid(), STDOUT_FILENO);
	ft_putstr_fd("\n", STDOUT_FILENO);

	setup_sigactions(server_handler);

	while (1)
		pause();
	return (0);
}
