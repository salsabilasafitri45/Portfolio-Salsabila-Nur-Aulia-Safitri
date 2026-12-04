/*
 * bunga.c - Program menggambar bunga di terminal (Bahasa C)
 * Bunga dengan dua lapis kelopak: 16 kelopak luar + 8 kelopak dalam
 *
 * Cara compile & jalankan (di terminal VS Code):
 *   gcc bunga.c -o bunga -lm
 *   ./bunga          (Linux / macOS)
 *   bunga.exe        (Windows)
 */

#include <stdio.h>
#include <math.h>

#define LEBAR   71
#define TINGGI  35
#define PI      3.14159265358979

/* Kode warna ANSI */
#define MERAH   "\033[1;31m"
#define PINK    "\033[1;35m"
#define KUNING  "\033[1;33m"
#define HIJAU   "\033[1;32m"
#define RESET   "\033[0m"

int main(void)
{
    /* Posisi tengah kepala bunga */
    double cx = LEBAR / 2.0;
    double cy = 12.0;

    /* Jumlah kelopak tiap lapisan (pakai bilangan genap) */
    int kelopakLuar  = 16;
    int kelopakDalam = 8;
    int x, y;

    printf("\n");

    for (y = 0; y < TINGGI; y++) {
        for (x = 0; x < LEBAR; x++) {
            /* Karakter terminal lebih tinggi daripada lebarnya,
               jadi sumbu x dibagi 2 supaya bentuknya tidak gepeng */
            double dx = (x - cx) / 2.0;
            double dy = y - cy;
            double r = sqrt(dx * dx + dy * dy);
            double sudut = atan2(dy, dx);

            /* Batas kelopak: jari-jari berubah mengikuti sudut.
               pow(..., 0.6) membuat ujung kelopak lebih membulat. */
            double batasLuar = 5.0 + 5.5 * pow(fabs(cos(kelopakLuar / 2.0 * sudut)), 0.6);

            /* Kelopak dalam diputar sedikit (+PI/2) supaya
               letaknya berselang-seling dengan kelopak luar */
            double batasDalam = 3.8 + 2.7 * pow(fabs(cos(kelopakDalam / 2.0 * sudut + PI / 2)), 0.6);

            /* Daun kiri & kanan (bentuk elips) */
            double dlx = (x - (cx - 8.5)) / 2.0, dly = y - 29.0;
            double drx = (x - (cx + 8.5)) / 2.0, dry = y - 26.0;
            int daunKiri  = (dlx * dlx) / 16.0 + (dly * dly) / 2.0 <= 1.0;
            int daunKanan = (drx * drx) / 16.0 + (dry * dry) / 2.0 <= 1.0;

            if (r <= 2.6) {
                printf(KUNING "@" RESET);            /* putik */
            } else if (r <= batasDalam) {
                if (r <= batasDalam - 1.2)
                    printf(MERAH "o" RESET);         /* isi kelopak dalam */
                else
                    printf(PINK "%%" RESET);         /* tepi kelopak dalam */
            } else if (r <= batasLuar) {
                if (r <= batasLuar - 1.2)
                    printf(PINK "*" RESET);          /* isi kelopak luar */
                else
                    printf(MERAH "#" RESET);         /* tepi kelopak luar */
            } else if (x == (int)cx && y > cy && y < TINGGI - 1) {
                printf(HIJAU "|" RESET);             /* batang */
            } else if (daunKiri || daunKanan) {
                printf(HIJAU "~" RESET);             /* daun */
            } else if (y == TINGGI - 1) {
                printf(HIJAU "^" RESET);             /* rumput */
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("            " PINK "Bunga untukmu dari program C :)" RESET "\n\n");
    return 0;
}
