#include <stdio.h>
int main() {
    int i, j;
    int x = 5;
    int a = 7, b = 10, c = 8, d = 8;
    for (i = 1; i <= x; i++) {

        for (j = x; j >= i; j--) {
            printf("*");
        }
        if (i == 1) d = 8;
        else if (i == 2) d = 12;
        else if (i == 3) d = 15;
        else if (i == 4) d = 17;
        printf("%d", a);
        a += d;
        
        printf(" %d", b);
        b += c;
        c -= 2;

        printf("\n");
    }
return 0;
}