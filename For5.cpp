#include <stdio.h>
int main() {
    int i, j, space;
    int tinggi = 5;
    
    for (i = 0; i < tinggi; i++) {
        for (space = 1; space <= (tinggi - i); space++)
        {
            printf(" ");
        }

        int a = 1;
        for (j = 0; j <= i; j++) {
            printf("%d ", a);
            a = a * (i - j) / (j + 1);
        }

        printf("\n");
    }
return 0;
}