#include <stdio.h>

void tambah (int x, int y) {
    printf("\nHasil tambah: %d\n", x + y);
}

void kurang (int x, int y) {
    printf("\nHasil kurang: %d\n", x - y);
}

void kali (int x, int y) {
    printf("\nHasil kali: %d\n", x * y);
}

void bagi (int x, int y) {
    if (y != 0) {
        printf("\nHasil bagi: %d\n", x / y);
    } else {
        printf("Pembagian dengan nol tidak diperbolehkan\n");
    }
}

int main() {
    int x, y, option;
    char end = 'E';

    while (end != 'N') {
        printf("\nGunakan 'N' untuk berhenti.\n");

        printf("Masukkan nilai x: ");
        scanf("%d", &x);

        printf("Masukkan nilai y: ");
        scanf("%d", &y);

        printf("\nOperasi Bilangan:\n");
        printf("1. Tambah (+)\n2. Kurang (-)\n3. Kali (x)\n4. Bagi (/)\nPilih: ");
        scanf("%d", &option);

        if(option == 1) {
            tambah(x,y);
        } else if (option == 2) {
            kurang(x,y);
        } else if (option == 3) {
            kali(x,y);
        } else if (option == 4) {
            bagi(x,y);
        } else {
             printf("\nMasukkan angka yang sesuai!\n");
        }

        printf("\nKetik 'N' untuk berhenti, atau karakter lain untuk lanjut: ");
        scanf(" %c", &end);
    }

    printf("\nProgram Selesai. Terima kasih!\n");
    return 0;
}