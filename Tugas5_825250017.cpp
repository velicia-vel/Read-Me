#include <stdio.h>

void blending(int p[][100], int q[][100], int r[][100], int a, int b, int x);

int main()
{
    int baris, kolom, transparansi;

    printf("Masukkan jumlah baris pada gambar: ");
    scanf("%d", &baris);
    printf("Masukkan jumlah kolom pada gambar: ");
    scanf("%d", &kolom);

    int mat1[100][100], mat2[100][100], hasil[100][100];

    printf("\nInput matriks gambar pertama:\n");
    for (int i = 0; i < baris; i++)
    {
        for (int j = 0; j < kolom; j++)
        {
            scanf("%d", &mat1[i][j]);
        }
    }

    printf("\nInput matriks gambar kedua:\n");
    for (int i = 0; i < baris; i++)
    {
        for (int j = 0; j < kolom; j++)
        {
            scanf("%d", &mat2[i][j]);
        }
    }

    printf("\nMasukkan nilai transparansi: ");
    scanf("%d", &transparansi);

    blending(mat1, mat2, hasil, baris, kolom, transparansi);

    printf("\nHasil Blending:\n");
    for (int i = 0; i < baris; i++)
    {
        for (int j = 0; j < kolom; j++)
        {
            printf("%d ", hasil[i][j]);
        }
        printf("\n");
    }
    return 0;
}

void blending(int p[][100], int q[][100], int r[][100], int a, int b, int x)
{
    //blend ini untuk ubah x yang tadinya persen (0-100) menjadi desimal (0-1), diubah menjadi desimal supaya hasil blending sesuai dengan proporsi
    float blend = x / 100.0;
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            r[i][j] = blend * q[i][j] + (1 - blend) * p[i][j];
        }
    }
}