#include <stdio.h>
#include <string.h>

int main()
{
    char nama[100][100];
    int i, batas;
    int jumlah = 0;
    int max = 0;
    int huruf_vokal = 0;

    printf("Masukkan banyak peserta yang terdaftar: ");
    scanf("%d", &batas);
    getchar();

    for (i = 0; i < batas; i++)
    {
        printf("Nama peserta %d: ", i + 1);
        fgets(nama[i], sizeof(nama[i]), stdin);

        nama[i][strcspn(nama[i], "\n")] = '\0';
    }

    printf("\nSeluruh nama peserta yang terdaftar:\n");
    for (i = 0; i < batas; i++)
    {
        printf("%s\n", nama[i]);
    }

    for (i = 0; i < batas; i++)
    {
        if (strlen(nama[i]) > 10)
        {
            jumlah++;
        }
    }

    printf("\nJumlah peserta dengan panjang nama lebih dari 10 karakter: %d\n", jumlah);

    for (i = 0; i < batas; i++)
    {
        if (strlen(nama[i]) > strlen(nama[max]))
        {
            max = i;
        }
    }

    printf("\nNama terpanjang di antara seluruh peserta: %s\n", nama[max]);

    for (i = 0; i < batas; i++)
    {
        int huruf = 0;
        for (int j = 0; j < strlen(nama[i]); j++)
        {
            char c = nama[i][j];
            char vokal[] = "aiueoAIUEO";
            if (strchr(vokal, c))
            {
                huruf++;
            }
        }
        if (huruf > 3)
        {
            huruf_vokal++;
        }
    }

    printf("\nJumlah peserta yang memiliki huruf vokal lebih dari 3 dalam namanya: %d\n", huruf_vokal);

    return 0;
}