#include <stdio.h>

// VARIABEL GLOBAL
int cek[1000] = {0}; // untuk melihat harga barang mana yang sudah dibaca, karena awalnya belum, jadi inisialisasi 0 dulu

// FUNGSI HEADER
void header()
{
    // menampilkan judul program
    printf("\n+====================================+\n");
    printf("|             FLASH SALE             |\n");
    printf("+====================================+\n");
}

// FUNGSI INPUT
void input(int hargaBarang[], int *n, int *target) // pakai pointer supaya yang sudah diisi difungsi bisa dibawa ke main
{

    printf("Banyak data: "); // input jumlah data barang
    scanf("%d", n);

    printf("Target saldo: "); // input target saldo e-wallet untuk pengguna
    scanf("%d", target);

    printf("\n");

    // masukkan elemen-elemen dalam array
    for (int i = 0; i < *n; i++)
    {
        printf("Harga Barang %d: ", i + 1);
        scanf("%d", &hargaBarang[i]);
    }
}

// FUNGSI CARI KOMBINASI
void carikombinasi(int hargaBarang[], int n, int target, int *harga1, int *harga2) // pakai pointer supaya yang sudah diisi difungsi bisa dibawa ke main
{
    *harga1 = -1, *harga2 = -1; // untuk menyimpan harga barang 1 dan barang 2, inisialisasi -1 karena belum ada kombinasi harga barang yang ditemukan

    // membaca setiap harga
    for (int i = 0; i < n; i++)
    {
        int kekurangan = target - hargaBarang[i];                               // variabel kekurangan untuk menyimpan harganya masih kurang berapa
        if (kekurangan >= 0 && kekurangan < 1000 && cek[kekurangan] == 1) // kondisinya tidak boleh negatif, tidak lebih dari 1000, dan harga pasangan sudah pernah muncul sebelumnya
        {
            *harga1 = kekurangan; // simpan1 diisi sama harga kurangnya
            *harga2 = hargaBarang[i];   // simpan2 diisi sama harga barangnya
            break;
        }
        cek[hargaBarang[i]] = 1; // harga barang sekarang disimpan sebagai “sudah pernah muncul”.
    }
}

// FUNGSI OUTPUT
void output(int harga1, int harga2)
{
    // jika sudah ditemukan, tampilkan hasilnya
    if (harga1 != -1)
    {
        printf("\n===== Kombinasi ditemukan! =====\n");
        printf("Harga Barang 1    : Rp %d.000\n", harga1);
        printf("Harga Barang 2    : Rp %d.000\n", harga2);
        printf("Total Kedua Barang: Rp %d.000\n", harga1 + harga2);
        printf("Sisa Saldo        : Rp 0\n");
    }
    // jika tidak ditemukan
    else
    {
        printf("\nKombinasi tidak memenuhi syarat!\n");
    }
}

// FUNGSI FOOTER
void footer()
{
    // menampilkan penutup program
    printf("\n+====================================+\n");
    printf("|          PROGRAM SELESAI           |\n");
    printf("+====================================+\n");
}

// MAIN
int main()
{
    int dataHarga[100], jumlahData, targetSaldo;
    int barang1, barang2;

    header();
    input(dataHarga, &jumlahData, &targetSaldo);
    carikombinasi(dataHarga, jumlahData, targetSaldo, &barang1, &barang2);
    output(barang1, barang2);
    footer();

    return 0;
}