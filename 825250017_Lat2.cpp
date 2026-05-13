#include <stdio.h>

int a,b;

void bilangan() {
    printf("Masukkan nilai a: ");
    scanf("%d", &a);
    printf("Masukkan nilai b: ");
    scanf("%d", &b);
}

void tambah() {
    printf("\nHasil tambah: %d\n", a + b);
}

void kurang() {
    printf("\nHasil kurang: %d\n", a - b);
}

void kali() {
    printf("\nHasil kali: %d\n", a * b);
}

void bagi() {
    if (b != 0) {
        printf("\nHasil bagi: %d\n", a / b);
    } else {
        printf("Pembagian dengan nol tidak diperbolehkan\n");
    }
}

int main() {
    int option;
    char end = 'E';

    while(end != 'N') {
        printf("Gunakan 'N' untuk berhenti.\n");
        bilangan();

        printf("\nOperasi Bilangan:\n");
        printf("1. Tambah (+)\n2. Kurang (-)\n3. Kali (x)\n4. Bagi (/)\nPilih: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                tambah();
                break;
            case 2:
                kurang();
                break;
            case 3:
                kali();
                break;
            case 4:
                bagi();
                break;
            default:
                printf("Masukkan angka yang sesuai!\n");
        }

        printf("\nKetik 'N' untuk berhenti, atau karakter lain untuk lanjut: ");
        scanf(" %c", &end);
    }

    printf("\nProgram Selesai. Terima kasih!\n");
    return 0;
}