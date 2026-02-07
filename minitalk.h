#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include "libft/libft.h"

/*
 * 너무 작으면 신호 유실로 글자 깨질 수 있음.
 * 너무 크면 100자 1초 조건에 걸릴 수 있음.
 * 보통 60~150 사이에서 환경 맞춰 조절.
 */
# define WAIT_US 200

void	setup_sigactions(void (*handler)(int, siginfo_t *, void *));
void	send_byte(pid_t server_pid, unsigned char byte);
void	send_string(pid_t server_pid, const char *s);

#endif
