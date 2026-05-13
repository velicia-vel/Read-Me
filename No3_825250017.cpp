#include <stdio.h>
#include <string.h>

// VARIABEL GLOBAL
long long timestamp[100]; // array untuk menyimpan waktu pesan
char kontak[100][50];     // array 2 dimensi menyimpan nama kontak (100 data, max 50 karakter)
int n;                    // jumlah data

// FUNGSI HEADER
void header()
{
    // menampilkan judul program
    printf("\n+====================================+\n");
    printf("|      SISTEM FORENSIK DIGITAL       |\n");
    printf("+====================================+\n");
}

// FUNGSI INPUT
void input()
{
    // masukkan jumlah data
    printf("Banyak data: ");
    scanf("%d", &n);

    // masukkan nama kontak dan timestamp
    for (int i = 0; i < n; i++)
    {
        printf("\nData ke-%d\n", i + 1);
        printf("Timestamp : ");
        scanf("%lld", &timestamp[i]);
        printf("Nama      : ");
        scanf(" %[^\n]", kontak[i]);
    }
}

// FUNGSI SORTING
void sorting()
{
    // untuk mengurutkan data timestamp secara ascending menggunakan Bubble Sort.
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            // tukar timestamp tukar kontak
            if (timestamp[j] > timestamp[j + 1])
            {
                long long tempT = timestamp[j]; // tempat sementara Timestamp
                timestamp[j] = timestamp[j + 1];
                timestamp[j + 1] = tempT;

                char tempK[50]; // tempat sementara kontak
                strcpy(tempK, kontak[j]);
                strcpy(kontak[j], kontak[j + 1]);
                strcpy(kontak[j + 1], tempK);
            }
        }
    }
}

// FUNGSI TAMPILKAN DATA YANG URUT
void tampildata()
{
    // menampilkan data yang sudah urut dalam bentuk tabel
    printf("\nNo | Timestamp    | Kontak\n");
    printf("---+--------------+-------\n");
    for (int i = 0; i < n; i++)
    {
        printf("%2d | %lld | %s\n", i + 1, timestamp[i], kontak[i]);
    }
}

// FUNGSI KONTAK TERAKHIR SEBELUM KEJADIAN
void kontakTerakhir(int *idx) // pakai pointer supaya yang sudah diisi difungsi bisa dibawa ke main
{
    long long batas = 202605012300; // batas waktu kejadian (01 Mei 2026 pukul 23.00)
    long long maxTS = -1;           // menyimpan timestamp terbesar yang sebelum kejadian.
    *idx = -1;

    // cari kontak yang waktunya sebelum kejadian dan terbesar
    for (int i = 0; i < n; i++)
    {
        if (timestamp[i] <= batas && timestamp[i] > maxTS)
        {
            maxTS = timestamp[i];
            *idx = i; // tempat menyimpan posisi kontak yang terakhir
        }
    }
}

// FUNGSI TAMPILKAN DATA KONTAK TERAKHIR
void tampilkontak(int idx)
{
    // menampilkan kontak terakhir
    printf("\nKontak terakhir sebelum kejadian:\n");
    // jika ditemukan
    if (idx != -1)
    {
        printf("Nama      : %s\n", kontak[idx]);
        printf("Timestamp : %lld\n", timestamp[idx]);
    }
    // jika tidak ditemukan
    else
    {
        printf("Tidak ada kontak sebelum kejadian.\n");
    }
}

// FUNGSI CARI KONTAK
void cariKontak()
{
    char nama[50];
    printf("Masukkan nama kontak: ");
    scanf(" %[^\n]", nama); // supaya bisa input nama yang ada spasinya

    int found = 0; // penanda apakah nama ditemukan
    for (int i = 0; i < n; i++)
    {
        // strcmp membandingkan 2 string (hasilnya 0 kalau sama, bukan 0 kalau berbeda)
        if (strcmp(kontak[i], nama) == 0)
        {
            printf("Nama      : %s\n", kontak[i]);
            printf("Timestamp : %lld\n", timestamp[i]);
            found = 1;
        }
    }
    // jika found = 0
    if (!found)
        printf("Nama tidak ditemukan.\n");
}

// FUNGSI MENU
void menu()
{
    int pilihan;

    // menu pilihan
    do
    {
        printf("\n1. Cari Kontak\n");
        printf("2. Selesai\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);

        if (pilihan == 1)
            cariKontak();
        else if (pilihan == 2)
            printf("Program selesai.\n");
        else
            printf("Pilihan tidak valid!\n");

    } while (pilihan != 2);
}

// FUNGSI FOOTER
void footer()
{
    // menampilkan penutup program
    printf("\n+====================================+\n");
    printf("|          PROGRAM SELESAI           |\n");
    printf("+====================================+\n");
}

int main()
{
    int index = -1;

    header();
    input();
    sorting();
    tampildata();
    kontakTerakhir(&index);
    tampilkontak(index);
    menu();
    footer();

    return 0;
}