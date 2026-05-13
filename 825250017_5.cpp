#include <stdio.h>
int main() {
    int sks, lama_studi, skripsi, tulisan_ilmiah, skpi, sertifikasi;
    float ipk;

    printf("Masukkan SKS Anda: ");
    scanf("%d", &sks);

    printf("Masukkan IPK Anda: ");
    scanf("%f", &ipk);

    printf("Masukkan lama masa studi Anda: ");
    scanf("%d", &lama_studi);

    printf("Apakah Anda lulus skripsi? (1= ya, 0 = tidak): ");
    scanf("%d", &skripsi);

    printf("Apakah Anda sudah memiliki tulisan ilmiah? (1= sudah, 0 = belum): ");
    scanf("%d", &tulisan_ilmiah);

    printf("Masukkan SKPI Anda: ");
    scanf("%d", &skpi);

    printf("Apakah Anda sudah memiliki sertifikasi? (1= sudah, 0 = belum): ");
    scanf("%d", &sertifikasi);

    if (sks >= 144 && ipk >= 2.4 && lama_studi <= 16 && skripsi == 1 && tulisan_ilmiah == 1 && skpi >= 150 && sertifikasi == 1)
        printf("Anda dinyatakan lulus.\n");
    else {
        printf("Anda dinyatakan tidak lulus karena :\n");
    }
        if (sks < 144) {
        printf("-SKS belum memenuhi (minimum 144).\n");
        }
        if (ipk < 2.4) {
        printf("-IPK belum memenuhi (minimum 2.4).\n");
        }
        if (lama_studi > 16) {
        printf("-Lama masa studi melebihi batas (maksimum 16 semester).\n");
        }
        if (skripsi == 0) {
        printf("-Belum lulus skripsi.\n");
        }
        if (tulisan_ilmiah == 0) {
        printf("-Belum memiliki tulisan ilmiah.\n");
        }
        if (skpi < 150) {
        printf("-SKPI belum memenuhi (min 150).\n");
        }
        if (sertifikasi == 0) {
        printf("-Belum memiliki sertifikasi.\n");
    }
    
    return 0;
}