#include <stdio.h>
#include <string.h>

#define NAME_SIZE 21
#define DOB_SIZE 11

// Return 1 for complete input, 0 for oversized input, -1 at end of input.
int read_line(char input[], int size)
{
    if (fgets(input, size, stdin) == NULL)
        return -1;

    size_t end = strcspn(input, "\n");
    if (input[end] == '\n') {
        input[end] = '\0';
        return 1;
    }

    if (feof(stdin))
        return 1;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    return 0;
}

int main(void)
{
    char input_name[256], input_dob[256];
    char name[NAME_SIZE], dob[DOB_SIZE];

    while (1) {
        printf("Enter patient name: ");
        int name_status = read_line(input_name, sizeof(input_name));
        if (name_status == -1)
            return 1;

        printf("Enter date of birth (YYYY-MM-DD): ");
        int dob_status = read_line(input_dob, sizeof(input_dob));
        if (dob_status == -1)
            return 1;

        if (name_status == 0 || dob_status == 0 ||
            strlen(input_name) >= sizeof(name) ||
            strlen(input_dob) >= sizeof(dob)) {
            printf("Error: Input exceeds buffer size.\n");
            continue;
        }

        if (input_name[0] == '\0' || input_dob[0] == '\0') {
            printf("Error: Input cannot be empty.\n");
            continue;
        }

        strncpy(name, input_name, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';

        strncpy(dob, input_dob, sizeof(dob) - 1);
        dob[sizeof(dob) - 1] = '\0';

        printf("Data saved successfully.\n");
        break;
    }

    return 0;
}
