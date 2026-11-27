#include <stdio.h>
#include <stdlib.h>

void display(const int *ratings, int n) {
    int i;
    int total = 0;
    int max = 0;
    double avg;

    for (i = 0; i < n; i++) {
        total += ratings[i];
        if (ratings[i] > ratings[max]) {
            max = i;
        }
    }

    avg = (double)total / n;

    printf("Total ratings %d\n", total);
    printf("Average ratings %.2f\n", avg);
    printf("Highest rating count Category %d (%d ratings)\n", max, ratings[max]);
}

int main(void) {
    int n, i;
    int *ratings = NULL;
    char choice;

    printf("Enter the number of movie categories ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid\n");
        return 1;
    }

    ratings = (int *)malloc(n * sizeof(int));
    if (ratings == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter rating count for category %d: ", i);
        scanf("%d", &ratings[i]);
    }
    display(ratings, n);
    
    printf("\nDo you want to update rating count? (y/n) ");
    scanf(" %c", &choice);

    while (choice == 'y' || choice == 'Y') {
        int index, newRating;
        printf("Enter category index to update (0 to %d): ", n - 1);
        scanf("%d", &index);

        if (index >= 0 && index < n) {
            printf("Enter new rating count for category %d: ", index);
            scanf("%d", &newRating);
            ratings[index] = newRating;
            display(ratings, n);
        } else {
            printf("Invalid!\n");
        }

        printf("\nDo you want to update any category? (y/n): ");
        scanf(" %c", &choice);
    }
    free(ratings);
    ratings = NULL;
    printf("\nProgram ended\n");
    return 0;
}

