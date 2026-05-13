#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char judul[100][100];
    int i, j, jumlah = 0, n;
    int max = 0;
    int panjang;

    printf("Masukkan jumlah buku: ");
    scanf("%d", &n);
    getchar();

    for (i = 0; i < n; i++)
    {
        printf("Judul buku %d: ", i + 1);
        fgets(judul[i], sizeof(judul[i]), stdin);
        judul[i][strcspn(judul[i], "\n")] = '\0';
    }

    printf("\n====== Data Buku Sementara ======\n");
    for (i = 0; i < n; i++)
    {
        printf("%d. %s\n", i + 1, judul[i]);
    }

    printf("\nMasukkan panjang karakter yang dicari: ");
    scanf("%d", &panjang);

    for (i = 0; i < n; i++)
    {
        if (strlen(judul[i]) == panjang)
        {
            jumlah++;
        }
    }

    printf("\nJumlah judul buku yang memiliki panjang %d: %d\n", panjang, jumlah);

    for (i = 0; i < n; i++)
    {
        if (strlen(judul[i]) > strlen(judul[max]))
        {
            max = i;
        }
    }

    printf("\nJudul dengan karakter terbanyak: %s\n", judul[max]);

    printf("\nJudul buku yang memiliki karakter tertentu (misal huruf vokal, angka, atau simbol):\n");
    for (i = 0; i < n; i++)
    {
        int vokal = 0, angka = 0, simbol = 0;

        for (j = 0; j < strlen(judul[i]); j++)
        {
            char c = judul[i][j];

            if (strchr("aiueoAIUEO", c))
                vokal = 1;

            if (isdigit(c))
                angka = 1;

            if (!isalnum(c) && c != ' ')
                simbol = 1;
        }

        if (vokal || angka || simbol)
        {
            printf("- %s\n", judul[i]);
        }
    }

    printf("\n+-----------------+\n");
    printf("| Data Buku Akhir |\n");
    printf("+-----------------+\n");
    for (i = 0; i < n; i++)
    {
        printf("%d. %s\n", i + 1, judul[i]);
    }

    return 0;
}