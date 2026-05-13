#include <stdio.h>
int main() {
    int pin, ulang, input, kesempatan = 3;
    while (1) {
        printf("Masukkan PIN (4 digit): ");
        scanf("%d", &pin);
        if (pin < 1000 || pin > 9999) {
            printf("Error\n");
            continue;
        }
        printf("pilih 1 untuk simpan PIN, 0 untuk ulang: ");
        scanf("%d", &ulang);
        if (ulang == 1) break;
    }
    printf("\n=== Verifikasi PIN ===\n");
    while (kesempatan > 0) {
        printf("Masukkan PIN: ");
        scanf("%d", &input);
        if (input == pin) {
            printf("PIN benar! Akses diterima.\n");
            return 0;
        } else {
            kesempatan--; printf("PIN salah. Sisa kesempatan: %d\n", kesempatan);
        }
    }

    printf("Akun diblokir!\n");
    return 0;
}