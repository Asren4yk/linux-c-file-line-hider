#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_hider.h"

void print_usage(const char *program)
{
    printf("Usage:\n");
    printf("  %s hide <file> <line_number>\n", program);
    printf("  %s restore <file> <line_number>\n", program);
    printf("  %s --help\n", program);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        print_usage(argv[0]);
        return 1;
    }

if (strcmp(argv[1], "--help") == 0)
{
    print_usage(argv[0]);
    return 0;
}

    if (strcmp(argv[1], "hide") == 0)
    {
        if (argc != 4)
        {
            print_usage(argv[0]);
            return 1;
        }

        int line_number = atoi(argv[3]);

        return hide_line(argv[2], line_number);
    }

    if (strcmp(argv[1], "restore") == 0)
    {
        if (argc != 4)
        {
            print_usage(argv[0]);
            return 1;
        }

        int line_number = atoi(argv[3]);

        return restore_line(argv[2], line_number);
    }

    printf("Error: unknown command '%s'\n", argv[1]);
    print_usage(argv[0]);

    return 1;
}
