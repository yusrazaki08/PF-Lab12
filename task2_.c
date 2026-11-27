#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max 500
int Length(const char *str) {
    const char *ptr = str;
    while (*ptr != '\0') {
        ptr++;
    }
    return (int)(ptr - str);
}

int main(void) {
    int n, extra, i;
    char buffer[max];
    char **feedback = NULL;

    printf("Enter the number of feedback: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid\n");
        return 1;
    }
    getchar(); 

    feedback = (char **)malloc(n * sizeof(char *));
    if (feedback == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter feedback %d: ", i + 1);
        fgets(buffer, max, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; 

        feedback[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (feedback[i] == NULL) {
            printf("Memory allocation failed for entry %d.\n", i + 1);
            return 1;
        }
        strcpy(feedback[i], buffer);
    }

    printf("\nHow many additional feedback do you want to add? ");
    if (scanf("%d", &extra) == 1 && extra > 0) {
        getchar(); 
        char **temp = (char **)realloc(feedback, (n + extra) * sizeof(char *));
        if (temp == NULL) {
            printf("Memory reallocation failed\n");
        } else {
            feedback = temp;
            for (i = n; i < n + extra; i++) {
                printf("Enter feedback %d ", i + 1);
                fgets(buffer, max, stdin);
                buffer[strcspn(buffer, "\n")] = '\0';

                feedback[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
                if (feedback[i] == NULL) {
                    printf("Memory allocation failed for entry %d\n", i + 1);
                    return 1;
                }
                strcpy(feedback[i], buffer);
            }
            n += extra;
        }
    }

    int total = 0;
    char **currPtr = feedback;
    char **endPtr = feedback + n;
    char *longest = *feedback;
    int maxLen = Length(longest);

    while (currPtr < endPtr) {
        int currentLen = Length(*currPtr);
        total += currentLen;

        if (currentLen > maxLen) {
            maxLen = currentLen;
            longest = *currPtr;
        }
        currPtr++; 
    }
    for (i = 0; i < n; i++) {
        printf("%d. %s\n", i + 1, feedback[i]);
    }

    printf("\nTotal characters %d\n", total);
    printf("Longest feedback (%d characters) \"%s\"\n", maxLen, longest);
    
    for (i = 0; i < n; i++) {
        free(feedback[i]);
        feedback[i] = NULL;
    }
    free(feedback);
    feedback = NULL;

    printf("\memory freed\n");
    return 0;
}

