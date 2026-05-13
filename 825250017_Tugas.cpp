#include <stdio.h>

int main() {
    char rak[5][50];
    int stok[5];
    int pilihan, jumlah;
    char update;
    int i;

    printf("=== Program Inventori Gudang ===\n");
    printf("Masukkan jenis barang di rak (1-5):\n");
    for (i = 0; i < 5; i++) {
        printf("Rak %d: ", i + 1);
        scanf("%s", rak[i]);
    }

    printf("\nMasukkan jumlah stok di rak (1-5):\n");
    for (i = 0; i < 5; i++) {
        printf("Stok %s: ", rak[i]);
        scanf("%d", &stok[i]);
    }

    do {
        printf("\n=== Daftar Barang di Gudang ===\n");
        for (i = 0; i < 5; i++) {
            printf("%d. %s = %d\n", i + 1, rak[i], stok[i]);
        }

        printf("\nPilih rak yang ingin diubah (1-5), atau 0 untuk selesai: ");
        scanf("%d", &pilihan);

        if (pilihan == 0) break;

        if (pilihan >= 1 && pilihan <= 5) {
            printf("Tambah (T) atau Kurang (K)? ");
            scanf(" %c", &update);
            printf("Jumlah perubahan: ");
            scanf("%d", &jumlah);

            if (update == 'T' || update == 't') {
                stok[pilihan - 1] += jumlah;
                printf("Stok %s bertambah menjadi %d\n", rak[pilihan - 1], stok[pilihan - 1]);
            } 
            else if (update == 'K' || update == 'k') {
                if (stok[pilihan - 1] - jumlah < 0) {
                    printf("Error: Stok tidak boleh negatif!\n");
                } else {
                    stok[pilihan - 1] -= jumlah;
                    printf("Stok %s berkurang menjadi %d\n", rak[pilihan - 1], stok[pilihan - 1]);
                }
            } 
            else {
                printf("Input tidak valid!\n");
            }
        } else {
            printf("Pilihan tidak valid!\n");
        }

    } while (1);

    printf("\n=== Histogram Kapasitas Setiap Rak ===\n");
    for (i = 0; i < 5; i++) {
        printf("%s", rak[i]);
        for (int j = 0; j < stok[i]; j += 10) {
            printf("-");
        }
        printf(" %d\n", stok[i]);
    }

    printf("\nProgram selesai.\n");
    return 0;
}