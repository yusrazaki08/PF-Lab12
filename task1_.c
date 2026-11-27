#include <stdio.h>
#include <stdlib.h>

void calculate(const int *stock, int n) {
	int i;
    int total = 0;
    int min = 0;

    for (i = 0; i < n; i++) {
        total += stock[i];
        if (stock[i] < stock[min]) {
            min = i;
        }
    }

    double avg = (double)total / n;
    printf("Total stock: %d\n", total);
    printf("Average stock: %.2f\n", avg);
    printf("index with lowest stock: %d (Stock: %d)\n", min, stock[min]);
}

int main(void) {
    int n, i;
    printf("Enter number of book categories: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid\n");
        return 1;
    }

    int *stock = (int *)malloc(n * sizeof(int));
    if (stock == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter stock quantity for category %d: ", i);
        scanf("%d", &stock[i]);
    }
    calculate(stock, n);

    char choice;
    printf("\nDo you want to update the stock? (y/n): ");
    scanf(" %c", &choice);

    while (choice == 'y' || choice == 'Y') {
        int index, newStock;
        printf("Enter index to update (0 to %d): ", n - 1);
        scanf("%d", &index);

        if (index >= 0 && index < n) {
            printf("Enter new stock quantity for category %d: ", index);
            scanf("%d", &newStock);
            stock[index] = newStock;
            calculate(stock, n);
        } else {
            printf("Invalid!\n");
        }

        printf("\nWant to update another category? (y/n): ");
        scanf(" %c", &choice);
    }
    free(stock);
    stock = NULL;

    printf("\nMemory freed\n");
    return 0;
}

