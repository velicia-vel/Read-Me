#include <stdio.h>
int main() {
    float temp[7];
    float rata, max, min, total = 0;
    int i;

    for(i = 0; i < 7; i++) {
        printf("Masukkan temperatur hari %d: ", i+1);
        scanf("%f", &temp[i]);
        total += temp[i];
    }
    
    rata = total / 7;
    printf("\nRata-rata suhu selama 7 hari: %.2f\n", rata);

    max = temp[0];
    min = temp[0];

    for(i = 1; i < 7; i++) {
        if(temp[i] > max)
            max = temp[i];
        if(temp[i] < min)
            min = temp[i];
    }

    printf("\nSuhu paling dingin: %.2f\n", min);
    printf("\nSuhu paling panas: %.2f\n", max);

    return 0;
}