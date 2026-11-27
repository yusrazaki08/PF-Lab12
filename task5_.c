#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max 200
int Char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    } else if (ch >= 'a' && ch <= 'z') {
        return 2;
    } else if (ch >= '0' && ch <= '9') {
        return 3;
    } else {
        return 4;
    }
}
double Similarity(const char *pattern, const char *attempt) {
    int patternLen = (int)strlen(pattern);
    int attemptLen = (int)strlen(attempt);
    int compareLen = (patternLen < attemptLen) ? patternLen : attemptLen;
    int maxLen = (patternLen > attemptLen) ? patternLen : attemptLen;
    int matches = 0;
    int i;

    if (maxLen == 0) {
        return 100.0;
    }

    for (i = 0; i < compareLen; i++) {
        if (Char(pattern[i]) == Char(attempt[i])) {
            matches++;
        }
    }

    return ((double)matches / maxLen) * 100.0;
}

int main(void) {
    int n, i;
    char buffer[max];
    char *pattern = NULL;
    char **attempts = NULL;
    double *scores = NULL;
    int best = 0;

    printf("Enter number of participants ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid\n");
        return 1;
    }
    getchar(); 

    attempts = (char **)malloc(n * sizeof(char *));
    scores = (double *)malloc(n * sizeof(double));
    if (attempts == NULL || scores == NULL) {
        printf("Memory allocation failed\n");
        free(attempts);
        free(scores);
        return 1;
    }
    printf("Enter password pattern ");
    fgets(buffer, max, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    pattern = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
    if (pattern == NULL) {
        printf("Memory allocation failed\n");
        free(attempts);
        free(scores);
        return 1;
    }
    strcpy(pattern, buffer);

    for (i = 0; i < n; i++) {
        printf("Enter password for participant %d: ", i + 1);
        fgets(buffer, max, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        attempts[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (attempts[i] == NULL) {
            printf("Failed for participant %d.\n", i + 1);
            return 1;
        }
        strcpy(attempts[i], buffer);

        scores[i] = Similarity(pattern, attempts[i]);
    }
    printf("Results (Pattern \"%s\")\n", pattern);
    for (i = 0; i < n; i++) {
        printf("Participant %d %-15s, Similarity %.2f%%\n", i + 1, attempts[i], scores[i]);
        if (scores[i] > scores[best]) {
            best = i;
        }
    }

    printf("\nHighest Similarity \"%s\"(Participant %d with %.2f%%)\n", attempts[best], best + 1, scores[best]);

    free(pattern);
    pattern = NULL;

    for (i = 0; i < n; i++) {
        free(attempts[i]);
        attempts[i] = NULL;
    }
    free(attempts);
    attempts = NULL;
    free(scores);
    scores = NULL;

    printf("\Memory freed successfully\n");
    return 0;
}

