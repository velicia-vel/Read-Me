#include <stdio.h>
int main() {
    int rusuk;
    int luas, volume;
    
    printf("Masukkan rusuk: ");
    scanf("%d",&rusuk);

    luas = rusuk*rusuk;
    volume = rusuk*rusuk*rusuk;

    printf("Luas kubus = %d\n",luas);
    printf("Volume kubus = %d\n",volume);
    
    return 0;
}