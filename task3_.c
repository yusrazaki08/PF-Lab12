#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define max 100
int Digit(char *str) {
    while (*str != '\0') {
        if (*str >= '0' && *str <= '9') {
            return 1;
        }
        str++;
    }
    return 0;
}

int Alphabetic(const char *str) {
    if (*str == '\0') {
        return 0;
    }
    while (*str != '\0') {
        if (!isalpha((unsigned char)*str)) {
            return 0;
        }
        str++;
    }
    return 1;
}

int main(void) {
    int n, i, valid;
    char buffer[max];
    char **usernames = NULL;
    char **temp = NULL;

    printf("Enter the number of usernames ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid\n");
        return 1;
    }
    getchar(); 

    usernames = (char **)malloc(n * sizeof(char *));
    if (usernames == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter username %d: ", i + 1);
        fgets(buffer, max, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; 

        usernames[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (usernames[i] == NULL) {
            printf("Memory allocation failed for username %d\n", i + 1);
            return 1;
        }
        strcpy(usernames[i], buffer);
    }

    valid = 0;
    for (i = 0; i < n; i++) {
        if (Digit(usernames[i])) {
            free(usernames[i]); 
            usernames[i] = NULL;
        } else {
            usernames[valid] = usernames[i]; 
            valid++;
        }
    }
    if (valid > 0) {
        temp = (char **)realloc(usernames, valid * sizeof(char *));
        if (temp != NULL) {
            usernames = temp;
        }
    }
    if (valid == 0) {
        printf("No usernames\n");
    } else {
        int displayed = 0;
        for (i = 0; i < valid; i++) {
            if (Alphabetic(usernames[i])) {
                printf("%d. %s\n", displayed + 1, usernames[i]);
                displayed++;
            }
        }
        if (displayed == 0) {
            printf("Noalphabetic usernames found\n");
        }
    }

    for (i = 0; i < valid; i++) {
        free(usernames[i]);
        usernames[i] = NULL;
    }
    free(usernames);
    usernames = NULL;

    printf("\nmemory freed\n");
    return 0;
}

