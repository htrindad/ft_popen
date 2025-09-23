# FT_POPEN explanation
## By Hugo Parada (htrindad)

### First things

you will need to make the checks that are found here:

```c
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
```

you will only need 2 variables. An array for the file descriptors, and an int for the process id.


### Warnings

It seems that during the testings, executing "grep auto", **might cause the application to go on an infinte loop.**
