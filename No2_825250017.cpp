#include <stdio.h>

// FUNGSI HEADER
void header()
{
    // menampilkan judul program
    printf("\n+====================================+\n");
    printf("|       UJIAN PSIKOTES TAHAP 1       |\n");
    printf("+====================================+\n");
}

// FUNGSI INPUT
void input(int *x, int nilai[]) // pakai pointer supaya yang sudah diisi difungsi bisa dibawa ke main
{
    printf("Jumlah data: "); // masukkan jumlah data
    scanf("%d", x);

    printf("\n");
    
    // masukkan nilai-nilai peserta
    for (int i = 1; i <= *x; i++)
    {
        printf("Nilai %d: ", i);
        scanf("%d", &nilai[i]);
    }
}

// FUNGSI SHELL SORT
void shellsort(int nilai[], int x)
{
    // menentukan dan memperkecil gap
    for (int gap = x / 2; gap > 0; gap /= 2) // sama seperti a+=2 (a ditambah 2), jadi itu gap dibagi 2
    {
        // proses insertion sort untuk setiap elemen berdasarkan gap
        for (int i = gap + 1; i <= x; i++) // pergeseran baru terjadi ketika memasuki i=4 (bertemu dengan angka terkecil 5,2,6,4,1)
        {
            int temp = nilai[i]; // simpan angka yang mau dicek
            int j;
            // geser elemen-elemen sebelumnya jika lebih besar dari temp
            // tapi gesernya melompat sejauh 'gap'
            for (j = i; j > gap && nilai[j - gap] > temp; j -= gap)
            {
                nilai[j] = nilai[j - gap];
            }

            // letakkan temp di posisi yang benar
            nilai[j] = temp;
        }
    }
}

// FUNGSI TAMPILKAN HASIL YANG SUDAH DIURUTKAN
void tampil(int nilai[], int x)
{
    // menampilkan data yang sudah urut
    printf("\nData setelah diurutkan:\n");
    for (int i = 1; i <= x; i++)
    {
        printf("%d ", nilai[i]);
    }
}

// FUNGSI BINARY SEARCH
int binarysearch(int nilai[], int x, int kiri, int kanan)
{
    // inisialisasi supaya bisa dipakai, kalau tidak hasilnya akan random
    int j = 0;

    // jika memenuhi kondisi ini maka loop berhenti
    while (kiri <= kanan)
    {
        // rumus
        int tengah = (kiri + kanan) / 2;

        // x lebih kecil dari nilai tengah
        if (x <= nilai[tengah])
        {
            j = tengah;
            kanan = tengah - 1;
        }

        // x lebih besar dari nilai tengah
        else
        {
            kiri = tengah + 1;
        }
    }
    return j;
}

// FUNGSI DATA BARU
void databaru(int nilai[], int kandidat[], int *jumlah, int x, int dataAwal)
{
    int i;

    // isi i adalah jumlah data yang sudah dimasukkan tadi
    for (i = dataAwal; i <= x; i++)
    {
        // batas nilainya
        if (nilai[i] >= 75 && nilai[i] <= 90)
        {
            kandidat[*jumlah + 1] = nilai[i]; // kandidat itu tempat menyimpan jumlah peserta yang lanjut ke tahap wawancara
            (*jumlah)++;
        }
    }
}

// FUNGSI OUTPUT
void output(int jumlah, int kandidat[])
{
    int i;

    // tampilkan nilai peserta yang memenuhi syarat untuk lanjut ke tahap wawancara
    printf("\nKandidat yang lanjut ke tahap wawancara:\n");
    for (i = 1; i <= jumlah; i++)
    {
        printf("%d ", kandidat[i]);
    }

    printf("\n");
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
    int a, banyak = 0;
    int hasil[101];
    int peserta[101];

    header();
    input(&a, hasil);
    shellsort(hasil, a);
    tampil(hasil, a);

    int dataAwal = binarysearch(hasil, 75, 1, a);
    printf("\n\nIndeks awal nilai >= 75 : %d\n", dataAwal);

    databaru(hasil, peserta, &banyak, a, dataAwal);
    output(banyak, peserta);
    footer();

    return 0;
}