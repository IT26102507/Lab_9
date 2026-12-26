#include <stdio.h>
#include <string.h>

int read_line(char text[], int size)
{
    if (fgets(text, size, stdin) == NULL)
        return 0;

    size_t end = strcspn(text, "\n");
    if (text[end] == '\n') {
        text[end] = '\0';
        return 1;
    }

    // Reject input that does not fit in the line buffer.
    if (!feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        return 0;
    }

    return 1;
}

int main(void)
{
    char greeting[100], body[300], closing[100];
    char email[400] = "";

    printf("Enter greeting: ");
    if (!read_line(greeting, sizeof(greeting))) {
        printf("Error: Input too long or unavailable.\n");
        return 1;
    }

    printf("Enter body: ");
    if (!read_line(body, sizeof(body))) {
        printf("Error: Input too long or unavailable.\n");
        return 1;
    }

    printf("Enter closing: ");
    if (!read_line(closing, sizeof(closing))) {
        printf("Error: Input too long or unavailable.\n");
        return 1;
    }

    if (strlen(greeting) + strlen(body) + strlen(closing) + 2 >= sizeof(email)) {
        printf("Error: Email exceeds buffer size.\n");
        return 1;
    }

    strcat(email, greeting);
    strcat(email, " ");
    strncat(email, body, sizeof(email) - strlen(email) - 1);
    strcat(email, " ");
    strncat(email, closing, sizeof(email) - strlen(email) - 1);

    printf("%s\n", email);
    return 0;
}
