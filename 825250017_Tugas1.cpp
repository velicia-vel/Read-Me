#include <stdio.h>

float Hitung_Asuransi(int kodeladang, float tanggungan, float luas) {
    float biaya_standar, biaya;
    biaya_standar = 0.035 * tanggungan * luas;

    if (kodeladang == 4 || kodeladang == 5 || kodeladang == 6 || kodeladang == 7) {
        biaya = 2 * biaya_standar;
    } else {
        biaya = 1.5 * biaya_standar;
    }

    return biaya;
}

void slip_pembayaran(char nama_petani[50], int kode_ladang[3], float tanggungan[3], float luas[3], float biaya[3], int jumlah) {
    printf("\n===== SLIP PEMBAYARAN ASURANSI =====\n");
    printf("\nNama Petani : %s\n", nama_petani);

    float total = 0;
    for (int i = 0; i < jumlah; i++) {
        printf("\n%d. ", i + 1);
        switch (kode_ladang[i]) {
            case 1: 
            printf("Padi\n"); 
            break;
            case 2: 
            printf("Singkong\n"); 
            break;
            case 3: 
            printf("Jagung\n"); 
            break;
            case 4: 
            printf("Kacang Kedelai\n"); 
            break;
            case 5: 
            printf("Kentang\n"); 
            break;
            case 6: 
            printf("Bawang Merah\n"); 
            break;
            case 7: 
            printf("Cabai\n"); 
            break;
            default: 
            printf("Kode ladang tidak valid.\n"); 
            break;
        }

        printf("   Tanggungan per hektar : Rp %.2f\n", tanggungan[i]);
        printf("   Luas ladang           : %.2f hektar\n", luas[i]);
        printf("   Biaya Asuransi        : Rp %.2f\n", biaya[i]);
        total += biaya[i];
    }
    printf("\nTotal Asuransi : Rp %.2f\n", total);
    printf("\n=========== TERIMA KASIH ===========\n");
}

int main() {
    char nama_petani[50];
    int kode_ladang[3];
    float tanggungan[3], luas[3], biaya[3];
    int jumlah = 0;
    char selesai = 'S';

    printf("Masukkan nama petani: ");
    scanf("%s", nama_petani);

    while(jumlah < 3 && selesai != 'D') {
        printf("\nDAFTAR LADANG:\n");
        printf("1. Padi\n2. Singkong\n3. Jagung\n4. Kacang Kedelai\n5. Kentang\n6. Bawang Merah\n7. Cabai\n");
        printf("\nMasukkan kode ladang: ");
        scanf("%d", &kode_ladang[jumlah]);

        printf("Masukkan nilai tanggungan per hektar: ");
        scanf("%f", &tanggungan[jumlah]);
        printf("Masukkan luas tanah (hektar): ");
        scanf("%f", &luas[jumlah]);

        biaya[jumlah] = Hitung_Asuransi(kode_ladang[jumlah], tanggungan[jumlah], luas[jumlah]);
        printf("\nBiaya Asuransi untuk ladang: Rp %.2f\n", biaya[jumlah]);

        jumlah++;

        if (jumlah < 3) {
            printf("\nKetik 'D' untuk berhenti, atau karakter lain untuk lanjut: ");
            scanf(" %c", &selesai);
        }
    }

    slip_pembayaran(nama_petani, kode_ladang, tanggungan, luas, biaya, jumlah);

    return 0;
}