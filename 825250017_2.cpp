#include <stdio.h>
int main() {
    float pi = 3.14;
    float diameter, luas, keliling, jari_jari;
    
    printf("Masukkan diameter: ");
    scanf("%f",&diameter);

    jari_jari = diameter/2;
    keliling = pi*diameter;
    luas = pi*jari_jari*jari_jari;

    printf("Jari_jari lingkaran = $%.2f\n",jari_jari);
    printf("Keliling lingkaran = $%.2f\n",keliling);
    printf("Luas lingkaran = $%.2f\n",luas);

    return 0;
}