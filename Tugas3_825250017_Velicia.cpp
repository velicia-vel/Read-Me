// 1
#include <stdio.h>

void bagi_array(int A[], int D1[], int D2[], int n);

int main()
{
    int jml, jmlDuplikat;

    printf("Jumlah elemen array: ");
    scanf("%d", &jml);

    jmlDuplikat = jml / 2;
    int A[jml], arrDuplikat1[jmlDuplikat], arrDuplikat2[jmlDuplikat];

    printf("\nInput elemen arrayA: \n");
    for (int i = 0; i < jml; i++)
    {
        printf("A[%d]: ", i);
        scanf("%d", &A[i]);
    }

    printf("\narrayA[%d]: { ", jml);
    for (int i = 0; i < jml; i++)
    {
        printf("%d ", A[i]);
    }

    printf("}");

    bagi_array(A, arrDuplikat1, arrDuplikat2, jml);

    printf("\nDuplikat1[%d]: { ", jmlDuplikat);
    for (int i = 0; i < jmlDuplikat; i++)
    {
        printf("%d ", arrDuplikat1[i]);
    }

    printf("}");

    printf("\nDuplikat2[%d]: { ", jmlDuplikat);
    for (int i = 0; i < jmlDuplikat; i++)
    {
        printf("%d ", arrDuplikat2[i]);
    }

    printf("}");

    printf("\n");

    return 0;
}

void bagi_array(int A[], int D1[], int D2[], int n)
{
    int bagi = n / 2;

    for (int i = 0; i < bagi; i++)
    {
        D1[i] = A[i];
        D2[i] = A[i + bagi];
    }
}

/* // 2
#include <stdio.h>

void ganda_array(int array1[], int n, int gandaArray[])
{
    for (int i = 0; i < 2 * n; i++)
    {
        if (i < n)
        {
            gandaArray[i] = array1[i];
        }
        else
        {
            gandaArray[i] = 0;
        }
    }
}

int main()
{
    int x;

    printf("Banyak elemen array: ");
    scanf("%d", &x);

    int arrayA[x];
    int gandaArr[2 * x];

    printf("\nIsi arrayA: \n");
    for (int i = 0; i < x; i++)
    {
        printf("[%d] = ", i);
        scanf("%d", &arrayA[i]);
    }

    printf("\narrayA[%d] = { ", x);
    for (int i = 0; i < x; i++)
    {
        printf("%d ", arrayA[i]);
    }

    printf("}");

    ganda_array(arrayA, x, gandaArr);

    printf("\ngandaArr[%d] = { ", 2 * x);
    for (int i = 0; i < 2 * x; i++)
    {
        printf("%d ", gandaArr[i]);
    }

    printf("}");

    printf("\n");

    return 0;
} */