/*
 * bunga.c - Program menggambar bunga di terminal (Bahasa C)
 *
 * Cara compile & jalankan (di terminal VS Code):
 *   gcc bunga.c -o bunga -lm
 *   ./bunga          (Linux / macOS)
 *   bunga.exe        (Windows)
 */

#include <stdio.h>
#include <math.h>

#define LEBAR   61
#define TINGGI  31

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
    double cy = 10.0;
    int jumlahKelopak = 6;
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

            /* Batas kelopak: jari-jari berubah mengikuti sudut */
            double batasKelopak = 4.0 + 4.5 * fabs(cos(jumlahKelopak / 2.0 * sudut));

            /* Daun kiri & kanan (bentuk elips) */
            double dlx = (x - (cx - 9)) / 2.0, dly = y - 24.0;
            double drx = (x - (cx + 9)) / 2.0, dry = y - 21.0;
            int daunKiri  = (dlx * dlx) / 16.0 + (dly * dly) / 2.0 <= 1.0;
            int daunKanan = (drx * drx) / 16.0 + (dry * dry) / 2.0 <= 1.0;

            if (r <= 2.5) {
                printf(KUNING "@" RESET);            /* putik */
            } else if (r <= batasKelopak) {
                if (r <= batasKelopak - 1.5)
                    printf(PINK "*" RESET);          /* isi kelopak */
                else
                    printf(MERAH "#" RESET);         /* tepi kelopak */
            } else if ((x == (int)cx) && y > cy + 6 && y < TINGGI - 1) {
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

    printf("        " PINK "Bunga untukmu dari program C :)" RESET "\n\n");
    return 0;
}
