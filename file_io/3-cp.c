#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

/**
 * copy_data - copies data from one file to another
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @file_from: source file name
 * @file_to: destination file name
 *
 * Return: 0 on success, 98 on read error, 99 on write error
 */
int copy_data(int fd_from, int fd_to, char *file_from, char *file_to)
{
	char buffer[1024];
	ssize_t r, w;
	size_t total;

	while ((r = read(fd_from, buffer, 1024)) > 0)
	{
		total = 0;
		while (total < (size_t)r)
		{
			w = write(fd_to, buffer + total, r - total);
			if (w <= 0)
			{
				dprintf(STDERR_FILENO, "Error: Can't write to %s\n", file_to);
				return (99);
			}
			total += w;
		}
	}
	if (r == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", file_from);
		return (98);
	}
	return (0);
}

/**
 * main - copies the content of one file to another
 * @argc: number of arguments
 * @argv: arguments
 *
 * Return: 0 on success or an error code
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to, result;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
	umask(0002);
	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		close(fd_from);
		exit(99);
	}
	result = copy_data(fd_from, fd_to, argv[1], argv[2]);
	if (close(fd_from) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_from);
		close(fd_to);
		exit(100);
	}
	if (close(fd_to) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_to);
		exit(100);
	}
	if (result != 0)
		exit(result);
	return (0);
}
