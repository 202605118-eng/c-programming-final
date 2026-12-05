#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define ITEM_COUNT 5
#define INPUT_SIZE 100
#define MAX_ITEM_QUANTITY 999

const char *itemNames[ITEM_COUNT] = {
    "Latte", "Americano", "Cappuccino", "Tea", "Muffin"
};
const int itemPricesCents[ITEM_COUNT] = {450, 300, 425, 250, 325};

int readInteger(const char *prompt, int minimum, int maximum) {
    char input[INPUT_SIZE];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            return -1;
        }
        errno = 0;
        value = strtol(input, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end == input || *end != '\0' || errno == ERANGE ||
            value < minimum || value > maximum) {
            printf("Please enter a whole number from %d to %d.\n", minimum, maximum);
            continue;
        }
        return (int)value;
    }
}

long readMoneyCents(const char *prompt) {
    char input[INPUT_SIZE];
    char *end;
    long dollars;
    int cents = 0;
    int decimalDigits = 0;

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            return -1;
        }
        errno = 0;
        dollars = strtol(input, &end, 10);
        if (end == input || errno == ERANGE || dollars < 0) {
            printf("Enter an amount such as 10 or 10.50.\n");
            continue;
        }
        if (*end == '.') {
            end++;
            if (!isdigit((unsigned char)*end)) {
                printf("Enter one or two digits after the decimal point.\n");
                continue;
            }
            cents = (*end - '0') * 10;
            end++;
            decimalDigits = 1;
            if (isdigit((unsigned char)*end)) {
                cents += *end - '0';
                end++;
                decimalDigits = 2;
            }
            (void)decimalDigits;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || dollars > (LONG_MAX - cents) / 100) {
            printf("Enter a valid amount such as 10 or 10.50.\n");
            continue;
        }
        return dollars * 100 + cents;
    }
}

void displayMenu(void) {
    int i;
    printf("\n========== CAFE MENU ==========\n");
    for (i = 0; i < ITEM_COUNT; i++) {
        printf("%d. %-12s $%d.%02d\n", i + 1, itemNames[i],
               itemPricesCents[i] / 100, itemPricesCents[i] % 100);
    }
}

long calculateTotalCents(const int quantities[]) {
    int i;
    long total = 0;
    for (i = 0; i < ITEM_COUNT; i++) {
        total += (long)quantities[i] * itemPricesCents[i];
    }
    return total;
}

void printReceipt(const int quantities[]) {
    int i;
    int hasItems = 0;
    long totalCents = calculateTotalCents(quantities);

    printf("\n=============== RECEIPT ===============\n");
    printf("%-14s %5s %10s %12s\n", "Item", "Qty", "Unit", "Subtotal");
    printf("----------------------------------------\n");
    for (i = 0; i < ITEM_COUNT; i++) {
        if (quantities[i] > 0) {
            long subtotal = (long)quantities[i] * itemPricesCents[i];
            printf("%-14s %5d $%8.2f $%10.2f\n", itemNames[i], quantities[i],
                   itemPricesCents[i] / 100.0, subtotal / 100.0);
            hasItems = 1;
        }
    }
    if (!hasItems) {
        printf("Your order is empty.\n");
    }
    printf("----------------------------------------\n");
    printf("TOTAL: $%.2f\n", totalCents / 100.0);
}

void addItem(int quantities[]) {
    int itemChoice;
    int quantity;

    displayMenu();
    itemChoice = readInteger("Choose a menu item (1-5): ", 1, ITEM_COUNT);
    if (itemChoice == -1) {
        return;
    }
    quantity = readInteger("Quantity (1-99): ", 1, 99);
    if (quantity == -1) {
        return;
    }
    if (quantities[itemChoice - 1] + quantity > MAX_ITEM_QUANTITY) {
        printf("The maximum for each menu item is %d.\n", MAX_ITEM_QUANTITY);
        return;
    }
    quantities[itemChoice - 1] += quantity;
    printf("Added %d x %s to your order.\n", quantity, itemNames[itemChoice - 1]);
}

void clearOrder(int quantities[]) {
    int i;
    for (i = 0; i < ITEM_COUNT; i++) {
        quantities[i] = 0;
    }
    printf("The order has been cleared.\n");
}

void checkout(int quantities[]) {
    int i;
    long totalCents = calculateTotalCents(quantities);
    long paidCents;

    if (totalCents == 0) {
        printf("There are no items to pay for. Add an item first.\n");
        return;
    }

    printReceipt(quantities);
    while (1) {
        paidCents = readMoneyCents("Payment amount (e.g. 20.00): $");
        if (paidCents == -1) {
            return;
        }
        if (paidCents < totalCents) {
            printf("Payment is short by $%.2f. Please enter enough to cover the total.\n",
                   (totalCents - paidCents) / 100.0);
            continue;
        }
        break;
    }

    printf("Change: $%.2f\n", (paidCents - totalCents) / 100.0);
    printf("Payment complete. Thank you!\n");
    for (i = 0; i < ITEM_COUNT; i++) {
        quantities[i] = 0;
    }
}

int main(void) {
    int quantities[ITEM_COUNT] = {0};
    int choice;

    printf("Welcome to the Cafe Order Program!\n");
    while (1) {
        printf("\n=============== MAIN MENU ===============\n");
        printf("1. Add an item\n");
        printf("2. View receipt\n");
        printf("3. Clear order\n");
        printf("4. Checkout and pay\n");
        printf("5. Exit\n");
        choice = readInteger("Choose an option (1-5): ", 1, 5);
        if (choice == -1) {
            printf("\nGoodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                addItem(quantities);
                break;
            case 2:
                printReceipt(quantities);
                break;
            case 3:
                clearOrder(quantities);
                break;
            case 4:
                checkout(quantities);
                break;
            case 5:
                printf("Goodbye! Thank you for visiting.\n");
                return 0;
        }
    }
    return 0;
}
