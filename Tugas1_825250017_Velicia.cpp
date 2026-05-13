#include <stdio.h>
#include <string.h>

typedef struct
{
    char nama[50];
    char jenis[30];
    int jam;
    float biaya;
} Kendaraan;

float biaya_parkir(char jenis[], int jam);
float total(Kendaraan k[], int n);
void cetak_struk(char nama[], Kendaraan k[], int n);

int main()
{
    int i, jumlah = 0, keluar = 0;
    char nama[50];
    float lama, total_seluruh;
    Kendaraan k[3];

    printf("\n=========== SISTEM PERHITUNGAN BIAYA PARKIR KENDARAAN (MOTOR, MOBIL, TRUK) ============\n");
    printf("Nama Pelanggan    : ");
    scanf("%s", nama);
    printf("Jumlah Kendaraan  : ");
    scanf("%d", &jumlah);

    if (jumlah > 3)
    {
        printf("\nMaksimal 3 kendaraan berbeda dalam satu hari!\n");
        return 0;
    }

    for (i = 0; i < jumlah; i++)
    {
        printf("\nKendaraan ke-%d\n", i + 1);

        printf("Jenis             : ");
        scanf("%s", k[i].jenis);
        if (strcmp(k[i].jenis, "Mobil") != 0 &&
            strcmp(k[i].jenis, "mobil") != 0 &&
            strcmp(k[i].jenis, "Motor") != 0 &&
            strcmp(k[i].jenis, "motor") != 0 &&
            strcmp(k[i].jenis, "Truk") != 0 &&
            strcmp(k[i].jenis, "truk") != 0)
        {
            printf("\nJenis Kendaraan tidak valid. Program Dihentikan!\n");
            return 0;
        }

        printf("Lama parkir (jam) : ");
        scanf("%d", &k[i].jam);

        k[i].biaya = biaya_parkir(k[i].jenis, k[i].jam);
    }

    cetak_struk(nama, k, jumlah);

    for (i = 0; i < jumlah; i++)
    {

        printf("\n========== STRUK PARKIR ==========\n");
        printf("Nama Pelanggan     : %s\n", nama);
        printf("Jenis Kendaraan    : %s\n", k[i].jenis);
        printf("Lama parkir (jam)  : %d\n", k[i].jam);
        printf("Biaya              : %.1f\n\n", k[i].biaya);
    }

    total_seluruh = total(k, jumlah);
    printf("Total Biaya = %.1f\n", total_seluruh);

    printf("\nData Berhasil Disimpan!\n");

    return 0;
}

float biaya_parkir(char jenis[], int jam)
{
    int tarif_dasar = 5000;
    float tarif_per_jam, biaya;

    if (strcmp(jenis, "Mobil") == 0 || strcmp(jenis, "mobil") == 0)
    {
        tarif_per_jam = tarif_dasar;
    }
    else if (strcmp(jenis, "Motor") == 0 || strcmp(jenis, "motor") == 0)
    {
        tarif_per_jam = 0.5 * tarif_dasar;
    }
    else if (strcmp(jenis, "Truk") == 0 || strcmp(jenis, "truk") == 0)
    {
        tarif_per_jam = 2 * tarif_dasar;
    }
    else
    {
        printf("\nJenis kendaraan tidak valid!\n");
        return 0;
    }

    biaya = tarif_per_jam * jam;
    if (jam > 5)
    {
        biaya = biaya - (0.1 * biaya);
    }

    return biaya;
}

float total(Kendaraan k[], int n)
{
    float total = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        total += k[i].biaya;
    }

    return total;
}

void cetak_struk(char nama[], Kendaraan k[], int n)
{
    FILE *fp;
    int i;
    float total_seluruh;

    fp = fopen("struk.txt", "w");

    for (i = 0; i < n; i++)
    {
        fprintf(fp, "========== STRUK PARKIR ==========\n");
        fprintf(fp, "Nama Pelanggan     : %s\n", nama);
        fprintf(fp, "Jenis Kendaraan    : %s\n", k[i].jenis);
        fprintf(fp, "Lama parkir (jam)  : %d\n", k[i].jam);
        fprintf(fp, "Biaya              : %.1f\n\n", k[i].biaya);
    }

    total_seluruh = total(k, n);
    fprintf(fp, "Total Biaya = %.1f\n", total_seluruh);

    fclose(fp);
}