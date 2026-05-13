#include <stdio.h>
int main() {
    int i, j, space;
    for (i = 5; i > 1; i -= 2) {
        for (space = 1; space <= (5 - i) / 2; space++)
        {
            printf(" ");
        }

        for (j = 1; j <= i; j++) {
            printf("*");
        }

        printf("\n");
    }

    for (i = 1; i <= 5; i += 2) {
        for (space = 1; space <= (5 - i) / 2; space++) {
            printf(" ");
        }

        for (j = 1; j <= i; j++) {
            printf("*");
        }

        printf("\n");
    }
return 0;
}