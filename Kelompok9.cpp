// jika denah tempat duduknya tidak muncul, pilih menu 3 atau reset data terlebih dahulu
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

char kursi[15][6];
int harga[3];
int bagasi[3];
int refund = 0;
int jumlahTiket;

typedef struct
{
    char nama[100];
    char kursi[5];
    char kelas[20];
    int hargaKursi;
    int hargaBagasi;
    int refundKursi;
    int refundBagasi;
    char tanggal[40];
} untukStrukPembelian;

untukStrukPembelian semuaTiket[500];
int jumlahPerKelas = 0;
int infoPembeli = 0;

void simpanFileHarga();
void simpanFileKursi();
void simpanFileBagasi();
void bacaFileHarga();
void bacaFileKursi();
void bacaFileBagasi();
void tampilanKursi();
void menuUtama();
void mencariInfoKursi();
int indeksKursi(int *row, int *col);
void subMenu();
void subPemesananKursi();
void subMembatalkanPesanan();
void subRekomendasiKursiTerbaik();
void subStrukPemesananTiket();
void date(char *demm);
void subStatistikKursi();
void subTotalPendapatan();
void adminResetData();
void adminLogin();
int cekLogin(const char *user, const char *pass);
void adminResetFileKursi();
void adminTotalPendapatan();
void bersihkanBuffer();

int main()
{
    simpanFileHarga();
    simpanFileBagasi();
    bacaFileKursi();
    bacaFileBagasi();
    bacaFileHarga();
    menuUtama();
}

void simpanFileKursi()
{
    FILE *fp = fopen("Kursi.txt", "w");
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            fprintf(fp, "%c", kursi[i][j]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

void simpanFileHarga()
{
    int kursiFirstClass = 1500000;
    int kursiBusinessClass = 1000000;
    int kursiEconomyClass = 600000;
    FILE *fp;
    fp = fopen("Harga.txt", "w");
    fprintf(fp, "%d\n%d\n%d", kursiFirstClass, kursiBusinessClass, kursiEconomyClass);
    fclose(fp);
}

void simpanFileBagasi()
{
    int bagasiA = 100000;
    int bagasiB = 175000;
    int bagasiC = 300000;
    FILE *fp;
    fp = fopen("Bagasi.txt", "w");
    fprintf(fp, "%d\n%d\n%d", bagasiA, bagasiB, bagasiC);
    fclose(fp);
}

void bacaFileHarga()
{
    FILE *fp;
    fp = fopen("Harga.txt", "r");
    for (int i = 0; i < 3; i++)
    {
        fscanf(fp, "%d", &harga[i]);
    }
    fgetc(fp);
    fclose(fp);
}

void bacaFileKursi()
{
    FILE *fp = fopen("Kursi.txt", "r");
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            fscanf(fp, " %c", &kursi[i][j]);
        }
    }
    fclose(fp);
}

void bacaFileBagasi()
{
    FILE *fp;
    fp = fopen("Bagasi.txt", "r");
    for (int i = 0; i < 3; i++)
    {
        fscanf(fp, "%d", &bagasi[i]);
    }
    fgetc(fp);
    fclose(fp);
}

void tampilanKursi()
{
    printf("\n+----------------------------------------+\n");
    printf("|     DENAH KURSI MASKAPAI UNTAR AIR     |\n");
    printf("+----------------------------------------+\n");
    printf("          ");
    for (char i = 'A'; i <= 'F'; i++)
    {
        printf("%c  ", i);
    }
    printf("\n");
    for (int i = 0; i < 15; i++)
    {
        for (int j = -1; j < 6; j++)
        {
            if (j == -1 && i < 9)
            {
                printf("Baris %d ", i + 1);
            }
            else if (j == -1 && i >= 9)
            {
                printf("Baris %d", i + 1);
            }
            else
            {
                printf("  %c", kursi[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void menuUtama()
{
    int pilihanMenuUtama;
    do
    {
        tampilanKursi();
        printf("\n----------------MENU UTAMA----------------\n");
        printf("1. Mencari Informasi Kursi\n");
        printf("2. Pemesanan Kursi\n");
        printf("3. Reset Data\n");
        printf("4. Keluar\n");
        printf("------------------------------------------\n\n");
        printf("Masukkan Pilihan: ");
        scanf("%d", &pilihanMenuUtama);

        switch (pilihanMenuUtama)
        {
        case 1:
            mencariInfoKursi();
            break;
        case 2:
            subMenu();
            break;
        case 3:
            adminResetData();
            break;
        case 4:
            printf("\nProgram Selesai.\n");
            break;
        default:
            printf("Pilihan tidak valid!\n");
        }
    } while (pilihanMenuUtama != 4);
}

void mencariInfoKursi()
{
    int row, column;
    char tiket[5];
    int hasil;

    printf("\nMasukkan Kursi yang Ingin Anda Cek: ");
    scanf("%3s", tiket);
    int panjang = strlen(tiket);

    if (panjang != 2 && panjang != 3)
    {
        printf("Input Tidak Valid.\n");
    }
    else if (panjang == 2)
    {
        if (!isdigit(tiket[0]) || !isalpha(tiket[1]))
        {
            printf("Input Tidak Valid.\n");
        }

        row = (tiket[0] - '0') - 1;
        column = toupper(tiket[1]) - 'A';
        if (row < 0 || row > 14 || column < 0 || column > 5)
        {
            printf("Nomor kursi tidak valid!\n");
        }
    }
    else if (panjang == 2)
    {
        if (!isdigit(tiket[0]) || !isdigit(tiket[1]) || !isalpha(tiket[2]))
        {
            printf("Input Tidak Valid.\n");
        }

        int baris = (tiket[0] - '0') * 10 + (tiket[1] - '0');
        row = baris - 1;
        column = toupper(tiket[2]) - 'A';

        if (row < 0 || row > 14 || column < 0 || column > 5)
        {
            printf("Nomor kursi tidak valid!\n");
        }
        hasil = indeksKursi(&row, &column);
        if (hasil == 1)
        {
            printf("\nKursi Masih Kosong.\n");
        }
        else if (hasil == 0)
        {
            printf("\nKursi Terisi Tanpa Bagasi.\n");
        }
        else
        {
            printf("\nKursi Terisi Dengan Tambahan Bagasi.\n");
        }
    }
}

int indeksKursi(int *row, int *col)
{
    if (kursi[*row][*col] == '.')
    {
        return 1;
    }
    else if (kursi[*row][*col] == 'A')
    {
        return 2;
    }
    else if (kursi[*row][*col] == 'B')
    {
        return 3;
    }
    else if (kursi[*row][*col] == 'C')
    {
        return 4;
    }
    else
    {
        return 0;
    }
}

void subMenu()
{
    int pilihanSubMenu;
    do
    {
        tampilanKursi();
        printf("\n-----------------SUB MENU-----------------\n");
        printf("1. Pesan Kursi\n");
        printf("2. Batalkan Pesanan\n");
        printf("3. Rekomendasi Kursi Terbaik\n");
        printf("4. Struk Pemesanan\n");
        printf("5. Statistik\n");
        printf("6. Total Pendapatan\n");
        printf("7. Kembali Ke Menu Utama\n");
        printf("------------------------------------------\n\n");
        printf("Masukkan Pilihan: ");
        scanf("%d", &pilihanSubMenu);
        switch (pilihanSubMenu)
        {
        case 1:
            subPemesananKursi();
            break;
        case 2:
            subMembatalkanPesanan();
            break;
        case 3:
            subRekomendasiKursiTerbaik();
            break;
        case 4:
            subStrukPemesananTiket();
            break;
        case 5:
            subStatistikKursi();
            break;
        case 6:
            subTotalPendapatan();
            break;
        case 7:
            break;
        default:
            printf("Input Tidak Valid!\n");
        }
    } while (pilihanSubMenu != 7);
}

void subPemesananKursi()
{
    char inputKursi;
    char tiket[5];
    char pilihanBagasi, bagasiOp;
    int coloumn, row, kelas;
    char namaPemesan[100];

    printf("\n---------------PESAN KURSI----------------\n");
    printf("HARGA KURSI\n1. FIRST CLASS: 1500000\n2. BUSINESS CLASS: 1000000\n3. ECONOMY CLASS: 600000\n");
    printf("------------------------------------------\n");
    printf("TAMBAH BAGASI\nA(0-5KG): 100000\nB(>5KG-10): 175000\nC(>10KG-20KG): 300000\n");
    printf("------------------------------------------\n\n");
    printf("Masukkan Jumlah Tiket: ");
    scanf("%d", &jumlahTiket);
    getchar();

    int sisaTiket = jumlahTiket;

    while (sisaTiket > 0)
    {
        int sisaKursiKosong = 0;
        for (int i1 = 0; i1 < 15; i1++)
        {
            for (int j1 = 0; j1 < 6; j1++)
            {
                if (kursi[i1][j1] == '.')
                {
                    sisaKursiKosong += 1;
                }
            }
        }

        if (jumlahTiket > sisaKursiKosong)
        {
            printf("Error!.");
            return;
        }

        printf("\nMasukkan Kelas yang Ingin dipilih(1/2/3): ");
        scanf("%d", &kelas);
        switch (kelas)
        {
        case 1:
            printf("\nMasukkan Jumlah Kursi di First Class yang Ingin Dipesan: ");
            scanf("%d", &jumlahPerKelas);
            while (getchar() != '\n')
                ;

            if (jumlahPerKelas > sisaTiket)
            {
                printf("\nSisa Jumlah Tiket yang Anda Masukkan: %d\n", sisaTiket);
                continue;
            }

            for (int j = 0; j < jumlahPerKelas; j++)
            {
                printf("\nMasukkan Nama Pemesan ke-%d: ", j + 1);
                fgets(namaPemesan, sizeof(namaPemesan), stdin);
                namaPemesan[strcspn(namaPemesan, "\n")] = 0;

                printf("\nMasukkan Nomor Kursi (Contoh 1A): ");
                scanf("%3s", tiket);
                while (getchar() != '\n')
                    ;

                int panjang = strlen(tiket);

                if (panjang != 2 && panjang != 3)
                {
                    printf("Input Tidak Valid.\n");
                    continue;
                }

                if (panjang == 2)
                {
                    if (!isdigit(tiket[0]) || !isalpha(tiket[1]))
                    {
                        printf("Input Tidak Valid.\n");
                        continue;
                    }

                    row = (tiket[0] - '0') - 1;
                    coloumn = toupper(tiket[1]) - 'A';

                    if (row < 0 || row > 14 || coloumn < 0 || coloumn > 5)
                    {
                        printf("Nomor kursi tidak valid!\n");
                        continue;
                    }
                }
                else
                {
                    if (!isdigit(tiket[0]) || !isdigit(tiket[1]) || !isalpha(tiket[2]))
                    {
                        printf("Input Tidak Valid.\n");
                        continue;
                    }

                    int baris = (tiket[0] - '0') * 10 + (tiket[1] - '0');
                    row = baris - 1;
                    coloumn = toupper(tiket[2]) - 'A';

                    if (row < 0 || row > 14 || coloumn < 0 || coloumn > 5)
                    {
                        printf("Nomor kursi tidak valid!\n");
                        continue;
                    }
                }

                if (kursi[row][coloumn] != '.')
                {
                    printf("Kursi sudah terisi! Pilih nomor lain.\n");
                    getchar();
                    continue;
                }

                if (row < 0 || row > 1)
                {
                    printf("Kursi yang Anda Pilih Bukan First Class\n");
                    getchar();
                    continue;
                }

                printf("\nIngin Menambah Bagasi(Y/N): ");
                scanf(" %c", &pilihanBagasi);
                getchar();
                if (pilihanBagasi == 'Y' || pilihanBagasi == 'y')
                {
                    printf("\nMasukkan Bagasi yang Diinginkan Untuk Tiket ke-%d(A/B/C): ", j + 1);
                    scanf(" %c", &bagasiOp);
                    getchar();
                    if (bagasiOp == 'A' || bagasiOp == 'a')
                    {
                        kursi[row][coloumn] = 'A';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[0];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else if (bagasiOp == 'B' || bagasiOp == 'b')
                    {
                        kursi[row][coloumn] = 'B';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[1];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else if (bagasiOp == 'C' || bagasiOp == 'c')
                    {
                        kursi[row][coloumn] = 'C';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[2];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else
                    {
                        printf("Input Tidak Valid!\n");
                        continue;
                    }
                }
                else if (pilihanBagasi == 'N' || pilihanBagasi == 'n')
                {
                    kursi[row][coloumn] = 'X';
                    semuaTiket[infoPembeli].hargaBagasi = 0;
                    printf("\nPembelian Diproses.\n");
                    simpanFileKursi();
                }
                else
                {
                    printf("Input Tidak Valid!\n");
                    continue;
                }
                strcpy(semuaTiket[infoPembeli].kelas, "First Class");
                strcpy(semuaTiket[infoPembeli].nama, namaPemesan);
                strcpy(semuaTiket[infoPembeli].kursi, tiket);
                semuaTiket[infoPembeli].hargaKursi = harga[0];
                date(semuaTiket[infoPembeli].tanggal);
                infoPembeli++;
            }
            sisaTiket -= jumlahPerKelas;
            break;
        case 2:
            printf("\nMasukkan Jumlah Kursi di Business Class yang Ingin Dipesan: ");
            scanf("%d", &jumlahPerKelas);
            while (getchar() != '\n')
                ;

            if (jumlahPerKelas > sisaTiket)
            {
                printf("\nSisa Jumlah Tiket yang Anda Masukkan: %d\n", sisaTiket);
                continue;
            }

            for (int j = 0; j < jumlahPerKelas; j++)
            {
                printf("\nMasukkan Nama Pemesan ke-%d: ", j + 1);
                fgets(namaPemesan, sizeof(namaPemesan), stdin);
                namaPemesan[strcspn(namaPemesan, "\n")] = 0;

                printf("\nMasukkan Nomor Kursi (Contoh 3A): ");
                scanf("%3s", tiket);
                while (getchar() != '\n')
                    ;

                int panjang = strlen(tiket);

                if (panjang != 2 && panjang != 3)
                {
                    printf("Input Tidak Valid.\n");
                    continue;
                }

                if (panjang == 2)
                {
                    if (!isdigit(tiket[0]) || !isalpha(tiket[1]))
                    {
                        printf("Input Tidak Valid.\n");
                        continue;
                    }

                    row = (tiket[0] - '0') - 1;
                    coloumn = toupper(tiket[1]) - 'A';

                    if (row < 0 || row > 14 || coloumn < 0 || coloumn > 5)
                    {
                        printf("Nomor kursi tidak valid!\n");
                        continue;
                    }
                }
                else
                {
                    if (!isdigit(tiket[0]) || !isdigit(tiket[1]) || !isalpha(tiket[2]))
                    {
                        printf("Input Tidak Valid.\n");
                        continue;
                    }

                    int baris = (tiket[0] - '0') * 10 + (tiket[1] - '0');
                    row = baris - 1;
                    coloumn = toupper(tiket[2]) - 'A';

                    if (row < 0 || row > 14 || coloumn < 0 || coloumn > 5)
                    {
                        printf("Nomor kursi tidak valid!\n");
                        continue;
                    }
                }

                if (kursi[row][coloumn] != '.')
                {
                    printf("Kursi sudah terisi! Pilih nomor lain.\n");
                    getchar();
                    continue;
                }

                if (row < 2 || row > 4)
                {
                    printf("Kursi yang Anda Pilih Bukan Business Class\n");
                    getchar();
                    continue;
                }

                printf("\nIngin Menambah Bagasi(Y/N): ");
                scanf(" %c", &pilihanBagasi);
                getchar();
                if (pilihanBagasi == 'Y' || pilihanBagasi == 'y')
                {
                    printf("\nMasukkan Bagasi yang Diinginkan Untuk Tiket ke-%d(A/B/C): ", j + 1);
                    scanf(" %c", &bagasiOp);
                    getchar();
                    if (bagasiOp == 'A' || bagasiOp == 'a')
                    {
                        kursi[row][coloumn] = 'A';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[0];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else if (bagasiOp == 'B' || bagasiOp == 'b')
                    {
                        kursi[row][coloumn] = 'B';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[1];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else if (bagasiOp == 'C' || bagasiOp == 'c')
                    {
                        kursi[row][coloumn] = 'C';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[2];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else
                    {
                        printf("Input Tidak Valid!\n");
                        continue;
                    }
                }
                else if (pilihanBagasi == 'N' || pilihanBagasi == 'n')
                {
                    kursi[row][coloumn] = 'X';
                    semuaTiket[infoPembeli].hargaBagasi = 0;
                    printf("\nPembelian Diproses.\n");
                    simpanFileKursi();
                }
                else
                {
                    printf("Input Tidak Valid!\n");
                    continue;
                }
                semuaTiket[infoPembeli].hargaKursi = harga[1];
                strcpy(semuaTiket[infoPembeli].kelas, "Business Class");
                strcpy(semuaTiket[infoPembeli].nama, namaPemesan);
                strcpy(semuaTiket[infoPembeli].kursi, tiket);
                date(semuaTiket[infoPembeli].tanggal);
                infoPembeli++;
            }
            sisaTiket -= jumlahPerKelas;
            break;
        case 3:
            printf("\nMasukkan Jumlah Kursi di Economy Class yang Ingin Dipesan: ");
            scanf("%d", &jumlahPerKelas);
            while (getchar() != '\n')
                ;

            if (jumlahPerKelas > sisaTiket)
            {
                printf("\nSisa Jumlah Tiket yang Anda Masukkan: %d\n", sisaTiket);
                continue;
            }

            for (int j = 0; j < jumlahPerKelas; j++)
            {
                printf("\nMasukkan Nama Pemesan ke-%d: ", j + 1);
                fgets(namaPemesan, sizeof(namaPemesan), stdin);
                namaPemesan[strcspn(namaPemesan, "\n")] = 0;

                printf("\nMasukkan Nomor Kursi (Contoh 6A): ");
                scanf("%3s", tiket);
                while (getchar() != '\n')
                    ;

                int panjang = strlen(tiket);

                if (panjang != 2 && panjang != 3)
                {
                    printf("Input Tidak Valid.\n");
                    continue;
                }

                if (panjang == 2)
                {
                    if (!isdigit(tiket[0]) || !isalpha(tiket[1]))
                    {
                        printf("Input Tidak Valid.\n");
                        continue;
                    }

                    row = (tiket[0] - '0') - 1;
                    coloumn = toupper(tiket[1]) - 'A';

                    if (row < 0 || row > 14 || coloumn < 0 || coloumn > 5)
                    {
                        printf("Nomor kursi tidak valid!\n");
                        continue;
                    }
                }
                else
                {
                    if (!isdigit(tiket[0]) || !isdigit(tiket[1]) || !isalpha(tiket[2]))
                    {
                        printf("Input Tidak Valid.\n");
                        continue;
                    }

                    int baris = (tiket[0] - '0') * 10 + (tiket[1] - '0');
                    row = baris - 1;
                    coloumn = toupper(tiket[2]) - 'A';

                    if (row < 0 || row > 14 || coloumn < 0 || coloumn > 5)
                    {
                        printf("Nomor kursi tidak valid!\n");
                        continue;
                    }
                }

                if (kursi[row][coloumn] != '.')
                {
                    printf("Kursi sudah terisi! Pilih nomor lain.\n");
                    getchar();
                    continue;
                }

                if (row < 5 || row > 14)
                {
                    printf("Kursi yang Anda Pilih Bukan Economy Class\n");
                    getchar();
                    continue;
                }

                printf("\nIngin Menambah Bagasi(Y/N): ");
                scanf(" %c", &pilihanBagasi);
                getchar();
                if (pilihanBagasi == 'Y' || pilihanBagasi == 'y')
                {
                    printf("\nMasukkan Bagasi yang Diinginkan Untuk Tiket ke-%d(A/B/C): ", j + 1);
                    scanf(" %c", &bagasiOp);
                    getchar();
                    if (bagasiOp == 'A' || bagasiOp == 'a')
                    {
                        kursi[row][coloumn] = 'A';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[0];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else if (bagasiOp == 'B' || bagasiOp == 'b')
                    {
                        kursi[row][coloumn] = 'B';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[1];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else if (bagasiOp == 'C' || bagasiOp == 'c')
                    {
                        kursi[row][coloumn] = 'C';
                        semuaTiket[infoPembeli].hargaBagasi = bagasi[2];
                        printf("\nPembelian Diproses.\n");
                        simpanFileKursi();
                    }
                    else
                    {
                        printf("Input Tidak Valid!\n");
                        continue;
                    }
                }
                else if (pilihanBagasi == 'N' || pilihanBagasi == 'n')
                {
                    kursi[row][coloumn] = 'X';
                    semuaTiket[infoPembeli].hargaBagasi = 0;
                    printf("\nPembelian Diproses.\n");
                    simpanFileKursi();
                }
                else
                {
                    printf("Input Tidak Valid!\n");
                    continue;
                }
                strcpy(semuaTiket[infoPembeli].kelas, "Economy Class");
                strcpy(semuaTiket[infoPembeli].nama, namaPemesan);
                semuaTiket[infoPembeli].hargaKursi = harga[2];
                strcpy(semuaTiket[infoPembeli].kursi, tiket);
                date(semuaTiket[infoPembeli].tanggal);
                infoPembeli++;
            }
            sisaTiket -= jumlahPerKelas;
            break;
        default:
        {
            printf("Input Tidak Valid.\n");
            continue;
        }
        }
    }
    subStrukPemesananTiket();
}

void subMembatalkanPesanan()
{
    int row, column;
    char tiket[5];
    int hasil, jumlah;
    semuaTiket[infoPembeli].refundBagasi = 0;
    semuaTiket[infoPembeli].refundKursi = 0;

    printf("\nMasukkan jumlah kursi yang ingin dibatalkan: ");
    scanf("%d", &jumlah);

    for (int i = 0; i < jumlah; i++)
    {
        printf("\nMasukkan Nomor Kursi (Contoh 1A): ");
        scanf("%3s", tiket);
        while (getchar() != '\n')
            ;

        int panjang = strlen(tiket);

        if (panjang != 2 && panjang != 3)
        {
            printf("Input Tidak Valid.\n");
            continue;
        }

        if (panjang == 2)
        {
            if (!isdigit(tiket[0]) || !isalpha(tiket[1]))
            {
                printf("Input Tidak Valid.\n");
                continue;
            }

            row = (tiket[0] - '0') - 1;
            column = toupper(tiket[1]) - 'A';

            if (row < 0 || row > 14 || column < 0 || column > 5)
            {
                printf("Nomor kursi tidak valid!\n");
                continue;
            }
        }
        else
        {
            if (!isdigit(tiket[0]) || !isdigit(tiket[1]) || !isalpha(tiket[2]))
            {
                printf("Input Tidak Valid.\n");
                continue;
            }

            int baris = (tiket[0] - '0') * 10 + (tiket[1] - '0');
            row = baris - 1;
            column = toupper(tiket[2]) - 'A';

            if (row < 0 || row > 14 || column < 0 || column > 5)
            {
                printf("Nomor kursi tidak valid!\n");
                continue;
            }
        }

        hasil = indeksKursi(&row, &column);

        if (hasil == 1)
        {
            printf("Kursi Tidak Pernah Dipesan.\n");
            continue;
        }
        else if (hasil == 2)
        {
            if (row >= 0 && row <= 1)
            {
                semuaTiket[infoPembeli].refundBagasi += bagasi[0];
            }
            else if (row >= 2 && row <= 4)
            {
                semuaTiket[infoPembeli].refundBagasi += bagasi[1];
            }
            else
            {
                semuaTiket[infoPembeli].refundBagasi += bagasi[2];
            }
            kursi[row][column] = '.';
            semuaTiket[infoPembeli].refundKursi += harga[0];
            printf("Pembatalan diproses.\n");
        }
        else if (hasil == 3)
        {
            if (row >= 0 && row <= 1)
            {
                semuaTiket[infoPembeli].refundKursi += harga[0];
            }
            else if (row >= 2 && row <= 4)
            {
                semuaTiket[infoPembeli].refundKursi += harga[1];
            }
            else
            {
                semuaTiket[infoPembeli].refundKursi += harga[2];
            }
            kursi[row][column] = '.';
            semuaTiket[infoPembeli].refundBagasi += bagasi[1];
            printf("\nPembatalan diproses.\n");
        }
        else if (hasil == 4)
        {
            if (row >= 0 && row <= 1)
            {
                semuaTiket[infoPembeli].refundKursi += harga[0];
            }
            else if (row >= 2 && row <= 4)
            {
                semuaTiket[infoPembeli].refundKursi += harga[1];
            }
            else
            {
                semuaTiket[infoPembeli].refundKursi += harga[2];
            }
            kursi[row][column] = '.';
            semuaTiket[infoPembeli].refundBagasi += bagasi[2];
            printf("\nPembatalan diproses.\n");
        }
        else
        {
            if (row >= 0 && row <= 1)
            {
                semuaTiket[infoPembeli].refundKursi += harga[0];
            }
            else if (row >= 2 && row <= 4)
            {
                semuaTiket[infoPembeli].refundKursi += harga[1];
            }
            else
            {
                semuaTiket[infoPembeli].refundKursi += harga[2];
            }
            kursi[row][column] = '.';
            printf("\nPembatalan diproses.\n");
        }
    }
    simpanFileKursi();
}

void subRekomendasiKursiTerbaik()
{
    int pilihan;
    char tiket[5];
    int nomor;
    char huruf;
    do
    {
        printf("\n-----------Masukkan tipe kelas------------\n");
        printf("1. First Class\n");
        printf("2. Business Class\n");
        printf("3. Economy Class\n");
        printf("Masukkan Pilihan: ");
        scanf("%d", &pilihan);
        switch (pilihan)
        {
        case 1:
            for (int i = 0; i < 2; i++)
            {
                for (int j = 0; j < 6; j++)
                {
                    if (kursi[i][j] == '.')
                    {
                        nomor = i + 1;
                        huruf = 'A' + j;
                        printf("\nRekomendasi Kursi Untuk Kamu di First Class: %d%c\n", i + 1, 'A' + j);
                        return;
                    }
                }
            }
            printf("\nTidak Ada Kursi Kosong di First Class.\n");
            break;

        case 2:
            for (int i = 2; i < 5; i++)
            {
                for (int j = 0; j < 6; j++)
                {
                    if (kursi[i][j] == '.')
                    {
                        nomor = i + 1;
                        huruf = 'A' + j;
                        printf("\nRekomendasi Kursi Untuk Kamu di Business Class: %d%c\n", i + 1, 'A' + j);
                        return;
                    }
                }
            }
            printf("\nTidak Ada Kursi Kosong di Business Class.\n");
            break;

        case 3:
            for (int i = 5; i < 15; i++)
            {
                for (int j = 0; j < 6; j++)
                {
                    if (kursi[i][j] == '.')
                    {
                        nomor = i + 1;
                        huruf = 'A' + j;
                        printf("\nRekomendasi Kursi Untuk Kamu di Economy Class: %d%c\n", i + 1, 'A' + j);
                        return;
                    }
                }
            }
            printf("\nTidak Ada Kursi Kosong di Economy Class.\n");
            break;
        default:
            printf("Input Tidak Valid! \n");
            break;
        }
    } while (pilihan != 1 && pilihan != 2 && pilihan != 3);
}

void subStrukPemesananTiket()
{
    system("cls");

    if (infoPembeli == 0)
    {
        printf("\n+----------------------------------------+\n");
        printf("|          BELUM ADA TRANSAKSI!          |\n");
        printf("+----------------------------------------+\n\n");
        return;
    }

    printf("\n+----------------------------------------+\n");
    printf("|         STRUK PEMESANAN TIKET!         |\n");
    printf("+----------------------------------------+\n");

    int totalKursi = 0;
    int totalBagasi = 0;

    for (int i = 0; i < infoPembeli; i++)
    {

        printf("\n\nWaktu Pembelian: %s", semuaTiket[i].tanggal);

        printf("\n------------------------------------------\n");
        printf("Tiket #%d\n", i + 1);
        printf("Nama Pemesan   : %s\n", semuaTiket[i].nama);
        printf("Kelas          : %s\n", semuaTiket[i].kelas);
        printf("Nomor Kursi    : %s\n", semuaTiket[i].kursi);
        printf("Harga Kursi    : Rp %d\n", semuaTiket[i].hargaKursi);

        if (semuaTiket[i].hargaBagasi > 0)
            printf("Tambahan Bagasi: Rp %d\n", semuaTiket[i].hargaBagasi);
        else
            printf("Tambahan Bagasi: Tidak Ada\n");

        printf("Tanggal Beli   : %s\n", semuaTiket[i].tanggal);

        totalKursi += semuaTiket[i].hargaKursi;
        totalBagasi += semuaTiket[i].hargaBagasi;
    }

    printf("\n------------------------------------------\n");
    printf("TOTAL HARGA KURSI : Rp %d\n", totalKursi);
    printf("TOTAL BAGASI      : Rp %d\n", totalBagasi);
    printf("------------------------------------------\n");
    printf("TOTAL PEMBAYARAN  : Rp %d\n", totalKursi + totalBagasi);
    printf("+----------------------------------------+\n\n");
}

void date(char *demm)
{
    time_t rawtime;
    struct tm *timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(demm, 40, "%d-%m-%Y  %H:%M:%S", timeinfo);
}

void subStatistikKursi()
{
    int total_first = 0, isi_first, total_business = 0, isi_business, total_economy = 0, isi_economy;

    int kursiKosong = 0;
    int kursikursi = 0;
    int bagasiA = 0, bagasiB = 0, bagasiC = 0;
    int tanpaBagasi = 0;

    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (i >= 0 && i <= 1)
            {
                if (kursi[i][j] == '.')
                {
                    kursiKosong++;
                    continue;
                }
                else if (kursi[i][j] == 'X')
                {
                    total_first++;
                    tanpaBagasi++;
                    continue;
                }
                else if (kursi[i][j] == 'A')
                {
                    bagasiA++;
                }
                else if (kursi[i][j] == 'B')
                {
                    bagasiB++;
                }
                else if (kursi[i][j] == 'C')
                {
                    bagasiC++;
                }
                total_first++;
            }
            else if (i >= 2 && i <= 4)
            {
                if (kursi[i][j] == '.')
                {
                    kursiKosong++;
                    continue;
                }
                else if (kursi[i][j] == 'X')
                {
                    total_business++;
                    tanpaBagasi++;
                    continue;
                }
                else if (kursi[i][j] == 'A')
                {
                    bagasiA++;
                }
                else if (kursi[i][j] == 'B')
                {
                    bagasiB++;
                }
                else if (kursi[i][j] == 'C')
                {
                    bagasiC++;
                }
                total_business++;
            }
            else if (i >= 5 && i <= 14)
            {
                if (kursi[i][j] == '.')
                {
                    kursiKosong++;
                    continue;
                }
                else if (kursi[i][j] == 'X')
                {
                    total_economy++;
                    tanpaBagasi++;
                    continue;
                }
                else if (kursi[i][j] == 'A')
                {
                    bagasiA++;
                }
                else if (kursi[i][j] == 'B')
                {
                    bagasiB++;
                }
                else if (kursi[i][j] == 'C')
                {
                    bagasiC++;
                }
                total_economy++;
            }
        }
    }

    printf("\n+----------------------------------------+\n");
    printf("|      STATISTIK MASKAPAI UNTAR AIR      |\n");
    printf("+----------------------------------------+\n");
    printf("Pemesanan Kursi First Class: ");
    for (int f = 0; f < total_first; f++)
    {
        printf("=");
    }
    printf("\n");
    printf("Pemesanan Kursi Business Class: ");
    for (int b = 0; b < total_business; b++)
    {
        printf("=");
    }
    printf("\n");
    printf("Pemesanan Kursi Ecomony Class: ");
    for (int e = 0; e < total_economy; e++)
    {
        printf("=");
    }
    printf("\n");
    printf("Pemesanan Kursi Kosong: ");
    for (int k = 0; k < kursiKosong; k++)
    {
        printf("=");
    }
    printf("\n");
    printf("Tambahan Bagasi A: ");
    for (int a = 0; a < bagasiA; a++)
    {
        printf("=");
    }
    printf("\n");
    printf("Tambahan Bagasi B: ");
    for (int b = 0; b < bagasiB; b++)
    {
        printf("=");
    }
    printf("\n");
    printf("Tambahan Bagasi C: ");
    for (int c = 0; c < bagasiC; c++)
    {
        printf("=");
    }
    printf("\n");
    printf("Kursi Tanpa Tambahan Bagasi: ");
    for (int t = 0; t < tanpaBagasi; t++)
    {
        printf("=");
    }
    printf("\n");
    printf("+----------------------------------------+\n");
}

void subTotalPendapatan()
{
    int totalHargaSeat = 0;
    int totalHargaBagasi = 0;
    printf("\n+----------------------------------------+\n");
    printf("|            TOTAL PENDAPATAN            |\n");
    printf("+----------------------------------------+\n");
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (kursi[i][j] == '.')
            {
                totalHargaSeat += 0;
                totalHargaBagasi += 0;
            }
            else if (kursi[i][j] == 'A')
            {
                totalHargaBagasi += bagasi[0];
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
            }
            else if (kursi[i][j] == 'B')
            {
                totalHargaBagasi += bagasi[1];
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
            }
            else if (kursi[i][j] == 'C')
            {
                totalHargaBagasi += bagasi[2];
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
            }
            else
            {
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
                totalHargaBagasi += 0;
            }
        }
    }
    printf("Total pendapatan dari pemesanan kursi: %d\n", totalHargaSeat);
    printf("Total pendapatan dari pemesanan bagasi: %d\n", totalHargaBagasi);
}

void adminResetData()
{
    adminLogin();
    adminTotalPendapatan();
    char pilih;
    while (pilih != 'N' && pilih != 'n' && pilih != 'Y' && pilih != 'y')
    {
        printf("\nYakin Ingin Mereset Data(Y/N): ");
        scanf(" %c", &pilih);
        getchar();
        if (pilih == 'Y' || pilih == 'y')
        {
            adminResetFileKursi();
            printf("Data Berhasil Direset.\n");
            break;
        }
        else if (pilih == 'N' || pilih == 'n')
        {
            printf("Data Tidak Direset.\n");
            break;
        }
        else
        {
            printf("Input Tidak Valid!\n");
        }
    }
}

void adminLogin()
{
    char usn[100];
    char pw[50];
    int loginBerhasil;
    do
    {
        printf("\n----------------LOGIN ADMIN---------------\n");
        printf("Masukkan Username: ");
        scanf("%s", usn);
        printf("Masukkan Password: ");
        scanf("%s", pw);
        loginBerhasil = cekLogin(usn, pw);
        getchar();
        if (!loginBerhasil)
        {
            printf("\nUsername atau Password Salah! Coba Lagi\n");
        }
    } while (!loginBerhasil);
}

int cekLogin(const char *user, const char *pass)
{
    return (strcmp(user, "admin") == 0 && strcmp(pass, "admin123") == 0);
}

void adminResetFileKursi()
{
    FILE *fp;
    fp = fopen("Kursi.txt", "w");
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            fprintf(fp, ".");
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    bacaFileKursi();
}

void adminTotalPendapatan()
{
    int totalHargaSeat = 0;
    int totalHargaBagasi = 0;
    printf("\n+----------------------------------------+\n");
    printf("|            TOTAL PENDAPATAN            |\n");
    printf("+----------------------------------------+\n");
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (kursi[i][j] == '.')
            {
                totalHargaSeat += 0;
                totalHargaBagasi += 0;
            }
            else if (kursi[i][j] == 'A')
            {
                totalHargaBagasi += bagasi[0];
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
            }
            else if (kursi[i][j] == 'B')
            {
                totalHargaBagasi += bagasi[1];
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
            }
            else if (kursi[i][j] == 'C')
            {
                totalHargaBagasi += bagasi[2];
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
            }
            else
            {
                if (i >= 0 && i <= 1)
                {
                    totalHargaSeat += harga[0];
                }
                else if (i >= 2 && i <= 4)
                {
                    totalHargaSeat += harga[1];
                }
                else
                {
                    totalHargaSeat += harga[2];
                }
                totalHargaBagasi += 0;
            }
        }
    }
    printf("Total pendapatan dari pemesanan kursi: %d\n", totalHargaSeat);
    printf("Total pendapatan dari pemesanan bagasi: %d\n", totalHargaBagasi);
}