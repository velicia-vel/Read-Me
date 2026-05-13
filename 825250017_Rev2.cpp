#include <stdio.h>
int main() {
    int x, y;

    printf("Masukkan bilangan bulat positif: ");
    scanf("%d", &x);

    printf("Masukkan bilangan bulat(boleh positif/negatif): ");
    scanf("%d", &y);

    for (int i = 0; i < x; i++) {
        int n = y + i * x;
        printf("%d ", n);
    }
return 0;
}