#include <unistd.h>
#include <stdlib.h> // For exit

void close_n_exit(int pipefd[2])
{
	close(pipefd[0]);
	close(pipefd[1]);
	exit(-1);
}

int ft_popen(char const *file, char *const argv[], char type)
{
	int fd[2];
	int pid;

	if (!file || !argv || (type != 'r' && type != 'w'))
		return -1;
	if (pipe(fd) < 0)
		return -1;
	pid = fork();
	if (pid < 0)
	{
		close(fd[0]);
		close(fd[1]);
		return -1;
	}
	if (!pid)
	{
		if (type == 'r')
		{
			close(fd[0]);
			if (dup2(fd[1], 1) < 0)
				close_n_exit(fd);
		}
		else
		{
			close(fd[1]);
			if (dup2(fd[0], 0) < 0)
				close_n_exit(fd);
		}
		close(fd[0]);
		close(fd[1]);
		execvp(file, argv);
		exit(-1); // execvp fail
	}
	if (type == 'r')
	{
		close(fd[1]);
		return fd[0];
	}
	else
	{
		close(fd[0]);
		return fd[1];
	}
}
