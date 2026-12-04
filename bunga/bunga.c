/*
 * bunga.c - Animasi bunga berputar di terminal (Bahasa C)
 * Bunga dengan dua lapis kelopak: 16 kelopak luar + 8 kelopak dalam.
 * Kelopak luar dan dalam berputar berlawanan arah.
 *
 * Cara compile & jalankan (di terminal VS Code):
 *   gcc bunga.c -o bunga -lm
 *   ./bunga          (Linux / macOS)
 *   bunga.exe        (Windows)
 *
 * Tekan Ctrl+C untuk berhenti.
 */

#ifndef _WIN32
#define _POSIX_C_SOURCE 199309L     /* supaya nanosleep() tersedia */
#endif

#include <stdio.h>
#include <math.h>
#include <signal.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#define LEBAR   71
#define TINGGI  35
#define PI      3.14159265358979

/* Kode warna ANSI */
#define MERAH   "\033[1;31m"
#define PINK    "\033[1;35m"
#define KUNING  "\033[1;33m"
#define HIJAU   "\033[1;32m"
#define RESET   "\033[0m"

/* Kode ANSI untuk mengatur layar */
#define BERSIHKAN_LAYAR  "\033[2J"
#define KURSOR_KE_ATAS   "\033[H"
#define SEMBUNYIKAN_KURSOR "\033[?25l"
#define TAMPILKAN_KURSOR   "\033[?25h"

static volatile sig_atomic_t berjalan = 1;

/* Dipanggil saat pengguna menekan Ctrl+C */
static void berhenti(int sinyal)
{
    (void)sinyal;
    berjalan = 0;
}

/* Jeda selama beberapa milidetik */
static void tunggu(int milidetik)
{
#ifdef _WIN32
    Sleep(milidetik);
#else
    struct timespec ts;
    ts.tv_sec = milidetik / 1000;
    ts.tv_nsec = (milidetik % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

/* Menggambar satu frame bunga dengan sudut putaran tertentu */
static void gambarBunga(double putaran)
{
    /* Posisi tengah kepala bunga */
    double cx = LEBAR / 2.0;
    double cy = 12.0;

    /* Jumlah kelopak tiap lapisan (pakai bilangan genap) */
    int kelopakLuar  = 16;
    int kelopakDalam = 8;
    int x, y;

    for (y = 0; y < TINGGI; y++) {
        for (x = 0; x < LEBAR; x++) {
            /* Karakter terminal lebih tinggi daripada lebarnya,
               jadi sumbu x dibagi 2 supaya bentuknya tidak gepeng */
            double dx = (x - cx) / 2.0;
            double dy = y - cy;
            double r = sqrt(dx * dx + dy * dy);
            double sudut = atan2(dy, dx);

            /* Kelopak luar berputar searah jarum jam,
               pow(..., 0.6) membuat ujung kelopak lebih membulat. */
            double batasLuar = 5.0 + 5.5 *
                pow(fabs(cos(kelopakLuar / 2.0 * (sudut - putaran))), 0.6);

            /* Kelopak dalam berputar berlawanan arah jarum jam dan
               diputar +PI/2 supaya berselang-seling dengan kelopak luar */
            double batasDalam = 3.8 + 2.7 *
                pow(fabs(cos(kelopakDalam / 2.0 * (sudut + putaran) + PI / 2)), 0.6);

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

    printf("            " PINK "Bunga untukmu dari program C :)" RESET "\n");
    printf("            (tekan Ctrl+C untuk berhenti)\n");
}

int main(void)
{
    double putaran = 0.0;
    double kecepatan = PI / 48;   /* besar putaran tiap frame (radian) */
    int jedaFrame = 60;           /* jeda antar frame (milidetik) */

#ifdef _WIN32
    /* Aktifkan warna ANSI di Command Prompt / PowerShell Windows */
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode))
        SetConsoleMode(hOut, mode | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
#endif

    /* Tampung output satu frame dulu, lalu cetak sekaligus
       supaya animasinya tidak berkedip */
    setvbuf(stdout, NULL, _IOFBF, 1 << 16);
    signal(SIGINT, berhenti);

    printf(BERSIHKAN_LAYAR SEMBUNYIKAN_KURSOR);

    while (berjalan) {
        printf(KURSOR_KE_ATAS);   /* gambar ulang dari pojok kiri atas */
        gambarBunga(putaran);
        fflush(stdout);

        putaran += kecepatan;
        if (putaran >= 2 * PI)
            putaran -= 2 * PI;

        tunggu(jedaFrame);
    }

    /* Kembalikan terminal seperti semula */
    printf(RESET TAMPILKAN_KURSOR "\nDadah! :)\n");
    fflush(stdout);
    return 0;
}
