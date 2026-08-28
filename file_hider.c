#include <stdio.h>
#include <string.h>

#include "file_hider.h"

#define MAX_LINE_LENGTH 1024
#define MAX_PATH_LENGTH 1024

int hide_line(const char *filename, int target_line)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Error: cannot open file '%s'\n", filename);
        return 1;
    }

    if (target_line <= 0)
    {
        printf("Error: line number must be greater than 0\n");
        fclose(file);
        return 1;
    }

    char output_name[MAX_PATH_LENGTH];

    snprintf(
        output_name,
        sizeof(output_name),
        "%s.hidden",
        filename
    );

    FILE *output = fopen(output_name, "w");

    if (output == NULL)
    {
        printf(
            "Error: cannot create output file '%s'\n",
            output_name
        );

        fclose(file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int current_line = 1;
    int found = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (current_line == target_line)
        {
            fprintf(output, "[HIDDEN]\n");
            fputs(line, output);
            found = 1;
        }
        else
        {
            fputs(line, output);
        }

        current_line++;
    }

    fclose(file);
    fclose(output);

    if (!found)
    {
        remove(output_name);

        printf(
            "Error: line %d does not exist\n",
            target_line
        );

        return 1;
    }

    printf(
        "Line %d hidden successfully.\n",
        target_line
    );

    printf(
        "Output: %s\n",
        output_name
    );

    return 0;
}

int restore_line(const char *filename, int target_line)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Error: cannot open file '%s'\n", filename);
        return 1;
    }

    if (target_line <= 0)
    {
        printf("Error: line number must be greater than 0\n");
        fclose(file);
        return 1;
    }

    char output_name[MAX_PATH_LENGTH];

    snprintf(
        output_name,
        sizeof(output_name),
        "%s.restored",
        filename
    );

    FILE *output = fopen(output_name, "w");

    if (output == NULL)
    {
        printf(
            "Error: cannot create output file '%s'\n",
            output_name
        );

        fclose(file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int current_line = 1;
    int found = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (current_line == target_line)
        {
            if (strcmp(line, "[HIDDEN]\n") == 0 ||
                strcmp(line, "[HIDDEN]") == 0)
            {
                if (fgets(line, sizeof(line), file) != NULL)
                {
                    fputs(line, output);
                    found = 1;
                    current_line++;
                }
                else
                {
                    printf(
                        "Error: hidden line has no stored content\n"
                    );

                    fclose(file);
                    fclose(output);
                    remove(output_name);

                    return 1;
                }
            }
            else
            {
                printf(
                    "Error: line %d is not hidden\n",
                    target_line
                );

                fclose(file);
                fclose(output);
                remove(output_name);

                return 1;
            }
        }
        else
        {
            fputs(line, output);
        }

        current_line++;
    }

    fclose(file);
    fclose(output);

    if (!found)
    {
        remove(output_name);

        printf(
            "Error: hidden line %d not found\n",
            target_line
        );

        return 1;
    }

    printf(
        "Line %d restored successfully.\n",
        target_line
    );

    printf(
        "Output: %s\n",
        output_name
    );

    return 0;
}
