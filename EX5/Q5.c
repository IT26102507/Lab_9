#include <stdio.h>
#include <string.h>
#include <ctype.h>

char *trim(char str[])
{
    while (isspace((unsigned char)*str))
        str++;

    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1]))
        str[--len] = '\0';

    return str;
}

int main(void)
{
    char input[256];

    printf("Enter name and account number separated by a comma: ");
    if (fgets(input, sizeof(input), stdin) == NULL)
        return 1;

    size_t end = strcspn(input, "\n");
    if (input[end] != '\n' && !feof(stdin)) {
        printf("Error: Input exceeds buffer size.\n");
        return 1;
    }
    input[end] = '\0';

    char *comma = strchr(input, ',');
    if (comma == NULL) {
        printf("Invalid input format.\n");
        return 1;
    }

    *comma = '\0';
    char *name = trim(input);
    char *account = trim(comma + 1);

    if (*name == '\0' || *account == '\0' ||
        strspn(account, "0123456789") != strlen(account)) {
        printf("Invalid account details.\n");
        return 1;
    }

    printf("Name: %s, Account Number: %s\n", name, account);
    return 0;
}
