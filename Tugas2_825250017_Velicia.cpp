#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char nama[50];
    int jenis;
    int jam;
    float biaya;
} Kendaraan;

void input(char nama[], int *jumlah);
void jenis_kendaraan(Kendaraan k[], int jumlah);
float hitung_parkir(int jenis, int jam);
float total(Kendaraan k[], int n);
void cetak_struk(char nama[], Kendaraan k[], int n);

int main()
{
    int jumlah;
    char nama[50];
    Kendaraan k[3];

    input(nama, &jumlah);

    jenis_kendaraan(k, jumlah);

    for (int i = 0; i < jumlah; i++)
    {
        printf("\nLama parkir kendaraan ke-%d (jam): ", i + 1);
        scanf("%d", &k[i].jam);

        k[i].biaya = hitung_parkir(k[i].jenis, k[i].jam);
    }

    cetak_struk(nama, k, jumlah);

    printf("\n========== STRUK PARKIR ==========\n");
    for (int i = 0; i < jumlah; i++)
    {
        printf("Nama Pelanggan        : %s\n", nama);
        if (k[i].jenis == 1)
        {
            printf("Jenis Kendaraan       : Mobil\n");
        }
        else if (k[i].jenis == 2)
        {
            printf("Jenis Kendaraan       : Motor\n");
        }
        else if (k[i].jenis == 3)
        {
            printf("Jenis Kendaraan       : Truk\n");
        }
        else
        {
            printf("Jenis Kendaraan       : Tidak valid\n");
        }
        printf("Lama parkir           : %d jam\n", k[i].jam);
        printf("Biaya                 : %.1f\n\n", k[i].biaya);
    }

    printf("Total Biaya = %.1f\n", total(k, jumlah));

    printf("\nData Berhasil Disimpan!\n");

    return 0;
}

void input(char nama[], int *jumlah)
{
    printf("\n=========== SISTEM PERHITUNGAN BIAYA PARKIR KENDARAAN (MOTOR, MOBIL, TRUK) ============\n");
    printf("Nama Pelanggan    : ");
    scanf("%s", nama);
    printf("Jumlah Kendaraan  : ");
    scanf("%d", jumlah);

    if (*jumlah > 3)
    {
        printf("\nMaksimal 3 kendaraan berbeda dalam satu hari!\n");
        exit(0);
    }
}

void jenis_kendaraan(Kendaraan k[], int jumlah)
{

    for (int i = 0; i < jumlah; i++)
    {
        printf("\nKendaraan ke-%d\n", i + 1);

        printf("Jenis (1 = Mobil, 2 = Motor, 3 = Truk): ");
        scanf("%d", &k[i].jenis);
    }
}

float hitung_parkir(int jenis, int jam)
{
    int tarif_dasar = 5000;
    int tarif_per_jam;

    if (jenis == 1)
        tarif_per_jam = tarif_dasar;
    else if (jenis == 2)
        tarif_per_jam = 0.5 * tarif_dasar;
    else if (jenis == 3)
        tarif_per_jam = 2 * tarif_dasar;
    else
        tarif_per_jam = 0;

    float biaya = tarif_per_jam * jam;

    if (jam > 5)
        biaya *= 0.9;

    return biaya;
}

float total(Kendaraan k[], int n)
{
    float total = 0;

    for (int i = 0; i < n; i++)
    {
        total += k[i].biaya;
    }

    return total;
}

void cetak_struk(char nama[], Kendaraan k[], int n)
{
    FILE *fp;

    fp = fopen("struk.txt", "w");

    if (fp == NULL)
    {
        printf("File tidak dapat dibuka!\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "========== STRUK PARKIR ==========\n");
        fprintf(fp, "Nama Pelanggan     : %s\n", nama);
        if (k[i].jenis == 1)
        {
            fprintf(fp, "Jenis              : Mobil\n");
        }
        else if (k[i].jenis == 2)
        {
            fprintf(fp, "Jenis              : Motor\n");
        }
        else if (k[i].jenis == 3)
        {
            fprintf(fp, "Jenis              : Truk\n");
        }
        else
        {
            fprintf(fp, "Jenis              : Tidak valid\n");
        }
        fprintf(fp, "Lama parkir        : %d jam\n", k[i].jam);
        fprintf(fp, "Biaya              : %.1f\n\n", k[i].biaya);
    }

    fprintf(fp, "Total Biaya = %.1f\n", total(k, n));

    fclose(fp);
}