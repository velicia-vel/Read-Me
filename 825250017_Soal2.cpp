#include <stdio.h>

typedef struct{
    char nama[50];
    int jumlah;
} List;

int main() {
    FILE *s;
    List item;
    int pilihan;

    do{
        printf("\n=== MENU FILE ===\n");
        printf("1. Tulis file baru\n");
        printf("2. Tambah data ke file\n");
        printf("3. Tampilkan isi file\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        if(pilihan == 1) {
            s = fopen("ShoppingList.txt", "w");
            if(s == NULL) {
                printf("File tidak dapat dibuka\n");
                return 0;
            }

            printf("Masukkan nama item: ");
            scanf("%s", item.nama);

            printf("Masukkan jumlah item: ");
            scanf("%d", &item.jumlah);

            fprintf(s, "%s %d\n", item.nama, item.jumlah);
            fclose(s);

            printf("File berhasil dibuat.\n");
        }

        else if(pilihan == 2) {
            s = fopen("ShoppingList.txt", "a");
            if(s == NULL) {
                fprintf(s, "File tidak dapat dibuka\n");
                return 0;
            }

            printf("Masukkan nama item: ");
            scanf("%s", item.nama);

            printf("Masukkan jumlah item: ");
            scanf("%d", &item.jumlah);

            fprintf(s, "%s %d\n", item.nama, item.jumlah);
            fclose(s);

            printf("File berhasil ditambahkan.\n");

        } 
        
        else if(pilihan == 3) {
            s = fopen("ShoppingList.txt", "r");
            if(s == NULL) {
                fprintf(s, "File tidak dapat dibuka\n");
                return 0;
            }

            printf("\n=== DATA DALAM FILE ===\n");

            while(fscanf(s, "%s %d", item.nama, &item.jumlah) != EOF) {
                printf("\nNama item   : %s\n", item.nama);
                printf("Jumlah item : %d\n", item.jumlah);
            }

            fclose(s);
        }

        else {
            printf("\nDone!\n");
        }

    } while(pilihan != 0);

    return 0;
}