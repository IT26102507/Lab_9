#include <stdio.h>
#include <ctype.h>
#include <string.h>

void format_name(char name[])
{
    if (name[0] == '\0')
        return;

    name[0] = (char)toupper((unsigned char)name[0]);
    for (int i = 1; name[i] != '\0'; i++) {
        name[i] = (char)tolower((unsigned char)name[i]);
    }
}

int main(void)
{
    char input[202];
    char first[100], last[100];

    printf("Enter first and last name: ");
    if (fgets(input, sizeof(input), stdin) == NULL)
        return 1;

    int count = sscanf(input, "%99s %99s", first, last);

    if (count < 1) {
        printf("Please enter a name.\n");
        return 1;
    }

    format_name(first);
    if (count == 1) {
        strcpy(last, "N/A");
    } else {
        format_name(last);
    }

    printf("%s %s\n", first, last);
    return 0;
}
