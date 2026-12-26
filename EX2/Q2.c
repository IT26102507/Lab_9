#include <stdio.h>
#include <string.h>

int main(void)
{
    char receipt[256];
    char order_id[64];

    printf("Enter receipt: ");
    if (fgets(receipt, sizeof(receipt), stdin) == NULL)
        return 1;

    char *start = strchr(receipt, '#');
    if (start == NULL) {
        printf("Order ID not found.\n");
        return 1;
    }
    start++;

    size_t length = strspn(start, "0123456789");
    if (length == 0 || length >= sizeof(order_id)) {
        printf("Invalid order ID.\n");
        return 1;
    }

    strncpy(order_id, start, length);
    order_id[length] = '\0';

    printf("Order ID: %s\n", order_id);
    return 0;
}
