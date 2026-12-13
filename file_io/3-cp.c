#include "main.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

/**
 * close_fd - closes a file descriptor or exits with code 100
 * @fd: file descriptor to close
 */
void close_fd(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * read_error - prints a read error and exits with code 98
 * @filename: name of the file that could not be read
 */
void read_error(const char *filename)
{
	dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", filename);
	exit(98);
}

/**
 * write_error - prints a write error and exits with code 99
 * @filename: name of the file that could not be written
 */
void write_error(const char *filename)
{
	dprintf(STDERR_FILENO, "Error: Can't write to %s\n", filename);
	exit(99);
}

/**
 * copy_file - copies the content of a file to another file
 * @file_from: name of the source file
 * @file_to: name of the destination file
 */
void copy_file(const char *file_from, const char *file_to)
{
	int from, to;
	ssize_t r, w;
	char buffer[1024];

	from = open(file_from, O_RDONLY);
	if (from == -1)
		read_error(file_from);

	r = read(from, buffer, sizeof(buffer));
	if (r == -1)
		read_error(file_from);

	to = open(file_to, O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (to == -1)
		write_error(file_to);

	while (r > 0)
	{
		w = write(to, buffer, r);
		if (w != r)
			write_error(file_to);

		r = read(from, buffer, sizeof(buffer));
		if (r == -1)
			read_error(file_from);
	}

	close_fd(from);
	close_fd(to);
}

/**
 * main - copies the content of a file to another file
 * @ac: argument count
 * @av: argument vector
 *
 * Return: Always 0.
 */
int main(int ac, char **av)
{
	if (ac != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	copy_file(av[1], av[2]);
	return (0);
}
