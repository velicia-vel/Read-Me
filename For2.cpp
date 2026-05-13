#include <stdio.h>
int main() {
    int i, j, space;
    int tinggi = 4;
    char huruf = 'A';
    for (i = 1; i <= tinggi; i++) {
        for (space = 1; space <= (tinggi - i); space++)
        {
            printf("  ");
        }

        for (j = 1; j <= i; j++) {
            printf("%c ", huruf);
            huruf++;
        }

        printf("\n");
    }
return 0;
}