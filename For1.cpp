#include <stdio.h>
int main() {
    int i;
    int x = 8;
    int a = 1, b = 1, c;

    for (i = 1; i <= x; i++) {
        printf("%d", a);
        c = a + b;
        a = b;
        b = c;

        printf(" ");
    }
return 0;
}