#include <stdio.h>
int main() {
    int nilai[10];
    int i;

    for(i = 0; i < 10; i++) {
        printf("Masukkan bilangan ke-%d: ", i+1);
        scanf("%d", &nilai[i]);
    }

    printf("\n==========DAFTAR==========\n");

    printf("\nBilangan ganjil:\n");
    for(i = 1; i < 10; i++) {
        if(nilai[i] % 2 == 1) {
            printf("%d ", nilai[i]);
        }
    }

    printf("\nBilangan genap:\n");
    for(i = 1; i < 10; i++) {
        if(nilai[i] % 2 == 0) {
            printf("%d ", nilai[i]);
        }
    }
    return 0;
}