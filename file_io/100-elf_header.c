
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <elf.h>

/**
 * get_value - Reads an integer from an ELF header.
 * @buf: Buffer containing the ELF header.
 * @offset: Starting position.
 * @size: Number of bytes.
 * @little: Endianness indicator.
 *
 * Return: The extracted value.
 */
unsigned long get_value(unsigned char *buf, int offset,
			int size, int little)
{
	unsigned long value = 0;
	int i;

	if (little)
	{
		for (i = size - 1; i >= 0; i--)
			value = (value << 8) | buf[offset + i];
	}
	else
	{
		for (i = 0; i < size; i++)
			value = (value << 8) | buf[offset + i];
	}
	return (value);
}

/**
 * print_osabi - Prints the ELF OS/ABI.
 * @osabi: OS/ABI identification value.
 */
void print_osabi(unsigned int osabi)
{
	printf("  OS/ABI:                            ");
	switch (osabi)
	{
	case ELFOSABI_SYSV:
		printf("UNIX - System V");
		break;
	case ELFOSABI_HPUX:
		printf("UNIX - HP-UX");
		break;
	case ELFOSABI_NETBSD:
		printf("UNIX - NetBSD");
		break;
	case ELFOSABI_GNU:
		printf("UNIX - GNU");
		break;
	case ELFOSABI_SOLARIS:
		printf("UNIX - Solaris");
		break;
	case ELFOSABI_AIX:
		printf("UNIX - AIX");
		break;
	case ELFOSABI_IRIX:
		printf("UNIX - IRIX");
		break;
	case ELFOSABI_FREEBSD:
		printf("UNIX - FreeBSD");
		break;
	case ELFOSABI_TRU64:
		printf("UNIX - TRU64");
		break;
	case ELFOSABI_OPENBSD:
		printf("UNIX - OpenBSD");
		break;
	default:
		printf("<unknown: %x>", osabi);
	}
	printf("\n");
}

/**
 * print_type - Prints the ELF file type.
 * @type: ELF file type value.
 */
void print_type(unsigned int type)
{
	printf("  Type:                              ");
	switch (type)
	{
	case ET_NONE:
		printf("NONE (None)");
		break;
	case ET_REL:
		printf("REL (Relocatable file)");
		break;
	case ET_EXEC:
		printf("EXEC (Executable file)");
		break;
	case ET_DYN:
		printf("DYN (Shared object file)");
		break;
	case ET_CORE:
		printf("CORE (Core file)");
		break;
	default:
		printf("<unknown: %x>", type);
	}
	printf("\n");
}

/**
 * display_header - Displays the ELF header information.
 * @buf: ELF header buffer.
 */
void display_header(unsigned char *buf)
{
	int little, i, size;
	unsigned long version, entry;
	unsigned int type;

	little = (buf[EI_DATA] == ELFDATA2LSB);
	size = (buf[EI_CLASS] == ELFCLASS32) ? 4 : 8;
	printf("ELF Header:\n  Magic:   ");
	for (i = 0; i < EI_NIDENT; i++)
	{
		printf("%02x", buf[i]);
		if (i < EI_NIDENT - 1)
			printf(" ");
	}
	printf("\n  Class:                             ");
	printf("%s\n", buf[EI_CLASS] == ELFCLASS32 ? "ELF32" : "ELF64");
	printf("  Data:                              ");
	if (little)
		printf("2's complement, little endian\n");
	else
		printf("2's complement, big endian\n");
	version = get_value(buf, 20, 4, little);
	printf("  Version:                           %lu ", version);
	if (version == EV_CURRENT)
		printf("(current)");
	printf("\n");
	print_osabi(buf[EI_OSABI]);
	printf("  ABI Version:                       %u\n", buf[EI_ABIVERSION]);
	type = (unsigned int)get_value(buf, 16, 2, little);
	print_type(type);
	entry = get_value(buf, 24, size, little);
	printf("  Entry point address:               0x%lx\n", entry);
}

/**
 * main - Displays information about an ELF file.
 * @argc: Number of arguments.
 * @argv: Array of arguments.
 *
 * Return: 0 on success, 98 on error.
 */
int main(int argc, char **argv)
{
	int fd, r;
	unsigned char buf[64];

	if (argc != 2)
	{
		fprintf(stderr, "Usage: elf_header elf_filename\n");
		return (98);
	}
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
	{
		fprintf(stderr, "Error: Can't read file %s\n", argv[1]);
		return (98);
	}
	r = read(fd, buf, sizeof(buf));
	close(fd);
	if (r < 64)
	{
		fprintf(stderr, "Error: Not a valid ELF file - %s\n", argv[1]);
		return (98);
	}
	if (buf[EI_MAG0] != ELFMAG0 || buf[EI_MAG1] != ELFMAG1 ||
	    buf[EI_MAG2] != ELFMAG2 || buf[EI_MAG3] != ELFMAG3 ||
	    (buf[EI_CLASS] != ELFCLASS32 && buf[EI_CLASS] != ELFCLASS64) ||
	    (buf[EI_DATA] != ELFDATA2LSB && buf[EI_DATA] != ELFDATA2MSB))
	{
		fprintf(stderr, "Error: Not a valid ELF file - %s\n", argv[1]);
		return (98);
	}
	display_header(buf);
	return (0);
}
