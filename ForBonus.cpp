#include <stdio.h>
int main() {
    int i, j;
    int tinggi = 4;
    int angka = 1;

    for (i = 1; i <= tinggi; i++) {

        for (j = 1; j <= 5; j++) {
            if (i % 2 == 1) {
                for (j = 1; j <= 5; j++) {
                    printf("%2d", angka);
                    angka++;
                    printf(" ");
                }

            } else {
                int x = angka + 4;
                for (j = 0; j < 5; j++) {
                    printf("%2d", x - j);
                    printf(" ");
                }
                angka += 5;
            }
        }

        printf("\n");
    }
return 0;
}