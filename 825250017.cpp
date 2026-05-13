#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main() {
    srand(time(0));
    int jawaban, hasil, x, y, pilih;
    int salah = 0;
    int skor = 0;
    int soal = 1;
    char operasi;

    printf("--------------------Game Hitung--------------------\n");
    printf("\nSelamat Datang di Game Perhitungan Arimatika (+, -, *, /).");
    printf("Sebelum Memulai, Silahkan Perhatikan Instruksi yang Diberikan!\n");
    printf("\nGame ini akan menampilkan operand dan operator secara random. Setiap jawaban yang benar akan diberi-kan skor, ");
    printf("Skor akhir akan ditampilkan di akhir permainan.\n");
    printf("\nSelamat Bermain!\n");
    
    while (soal <= 9 && salah < 3) {
        
        if (soal >= 1 && soal <= 3) {
            x = rand() % 10 + 1;
            y = rand() % 10 + 1;
        }
        else if (soal >= 4 && soal <= 6) {
            x = rand() % 30 + 1;
            y = rand() % 30 + 1;
        }
        else if (soal >= 7 && soal <= 9) {
            x = rand() % 60 + 1;
            y = rand() % 60 + 1;
        }
        
    pilih = rand() % 4 + 1;

    switch (pilih) {
            
        case 1:
          operasi = '+';
          hasil = x + y;

          break;

        case 2:
          operasi = '-';
          hasil = x - y;

          break;

        case 3:
          operasi = '*';
          hasil = x * y;

          break;

        case 4:
          operasi = '/';
          while (y == 0 || x % y != 0) {
                y = rand() % 10 + 1;
          hasil = x / y;
          operasi = '/';
          }
          
          break;
        }
    
    printf("\nSoal %d: %d %c %d = ", soal, x, operasi, y);
    scanf("%d", &jawaban);
    
    if (jawaban == hasil) {
        if (soal >= 1 && soal <= 3) {
            x = rand() % 10 + 1;
            y = rand() % 10 + 1;
            skor = skor + 5;
        }
        else if (soal >= 4 && soal <= 6) {
            x = rand() % 30 + 1;
            y = rand() % 30 + 1;
            skor = skor + 10;
        }
        else if (soal >= 7 && soal <= 9) {
            x = rand() % 60 + 1;
            y = rand() % 60 + 1;
            skor = skor + 15;
        }
    } else {
        skor = skor + 0;
        salah++;
    }
    if (salah >= 3) {
        printf("\nGame Over!\n");
    }
        soal++;
    }
    
    if (salah < 3) {
        printf("\nSelesai!\nSkor Akhir = %d\n", skor);
    }
    
    return 0;
}