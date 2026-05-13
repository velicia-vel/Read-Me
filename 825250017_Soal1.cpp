#include <stdio.h>

int main() {
    int nilai[5];
    int maxUser, maxFile;
    int i;
    FILE *n;

    for(i = 0; i < 5; i++) {
    printf("Masukkan bilangan ke-%d: ", i + 1);
    scanf("%d", &nilai[i]);
    }

    maxUser = nilai[0];
    for(i = 1; i < 5; i++) {
        if(nilai[i] > maxUser) {
            maxUser = nilai[i];
        }
    }
    printf("\nData yang sudah dimasukkan: ");
    for(i = 0; i < 5; i++) {
    printf("%d ", nilai[i]);
    }
    printf("\nNilai maksimal dari input user: %d\n", maxUser);

    n = fopen("MaxValue.txt", "r");
    if(n == NULL) {
        maxFile = 0;
    } else {
        fscanf(n, "%d", &maxFile);
        fclose(n);
    }

    printf("\nNilai maksimal di file sebelumnya: %d\n", maxFile);

    if(maxUser > maxFile) {
        n = fopen("MaxValue.txt", "w");
        fprintf(n, "%d", maxUser);
        fclose(n);
        printf("\n-----Nilai maksimal file di update!-----\n");
    } else {
        printf("\n-----Nilai maksimal file tetap!-----\n");
    }
    return 0;
}