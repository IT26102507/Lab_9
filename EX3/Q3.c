#include <stdio.h>
#include <string.h>
#include <ctype.h>

void lowercase(char text[])
{
    for (int i = 0; text[i] != '\0'; i++) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

int main(void)
{
    const char products[][50] = {"Camera", "Camp Stove", "Candle"};
    char search[100];

    printf("Enter product search: ");
    if (fgets(search, sizeof(search), stdin) == NULL)
        return 1;

    search[strcspn(search, "\n")] = '\0';
    lowercase(search);

    int found = 0;
    for (size_t i = 0; i < sizeof(products) / sizeof(products[0]); i++) {
        char product[50];
        strcpy(product, products[i]);
        lowercase(product);

        if (strstr(product, search) != NULL) {
            if (!found)
                printf("Products found: ");
            else
                printf(", ");

            printf("%s", products[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No products found.");

    printf("\n");
    return 0;
}
