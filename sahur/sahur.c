/*
 * sahur.c - Animasi ronda sahur berwarna di terminal (Bahasa C)
 *
 * Dua anak berpeci berjalan keliling kampung sambil memukul
 * kentongan "TUNG! TUNG! TUNG!" untuk membangunkan orang sahur.
 *
 * Cara compile & jalankan (di terminal VS Code):
 *   gcc sahur.c -o sahur
 *   ./sahur          (Linux / macOS)
 *   sahur.exe        (Windows)
 *
 * Tekan Ctrl+C untuk berhenti.
 */

#ifndef _WIN32
#define _POSIX_C_SOURCE 199309L     /* supaya nanosleep() tersedia */
#endif

#include <stdio.h>
#include <string.h>
#include <signal.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#define LEBAR   80
#define TINGGI  24

/* Daftar warna (indeks dipakai di buffer warna) */
enum {
    W_DEFAULT, W_MERAH, W_HIJAU, W_KUNING, W_BIRU,
    W_UNGU, W_CYAN, W_PUTIH, W_COKLAT, W_ABU, JUMLAH_WARNA
};

static const char *kodeWarna[JUMLAH_WARNA] = {
    "\033[0m",    /* default */
    "\033[1;31m", /* merah   */
    "\033[1;32m", /* hijau   */
    "\033[1;33m", /* kuning  */
    "\033[1;34m", /* biru    */
    "\033[1;35m", /* ungu    */
    "\033[1;36m", /* cyan    */
    "\033[1;37m", /* putih   */
    "\033[0;33m", /* coklat  */
    "\033[0;37m"  /* abu-abu */
};

/* Warna pelangi untuk tulisan */
static const int pelangi[] = { W_MERAH, W_KUNING, W_HIJAU, W_CYAN, W_BIRU, W_UNGU };
#define JUMLAH_PELANGI 6

/* Buffer layar: karakter dan warnanya */
static char layar[TINGGI][LEBAR];
static int  warna[TINGGI][LEBAR];

static volatile sig_atomic_t berjalan = 1;

static void berhenti(int sinyal)
{
    (void)sinyal;
    berjalan = 0;
}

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

/* ---------- Fungsi bantu menggambar ke buffer ---------- */

static void bersihkan(void)
{
    int x, y;
    for (y = 0; y < TINGGI; y++)
        for (x = 0; x < LEBAR; x++) {
            layar[y][x] = ' ';
            warna[y][x] = W_DEFAULT;
        }
}

static void titik(int x, int y, char c, int w)
{
    if (x >= 0 && x < LEBAR && y >= 0 && y < TINGGI) {
        layar[y][x] = c;
        warna[y][x] = w;
    }
}

/* Tulis teks satu warna; spasi dianggap transparan */
static void tulis(int x, int y, const char *teks, int w)
{
    int i;
    for (i = 0; teks[i]; i++)
        if (teks[i] != ' ')
            titik(x + i, y, teks[i], w);
}

/* Tulis teks dengan warna pelangi yang bergeser tiap frame */
static void tulisPelangi(int x, int y, const char *teks, int frame)
{
    int i;
    for (i = 0; teks[i]; i++)
        if (teks[i] != ' ')
            titik(x + i, y, teks[i], pelangi[(i + frame) % JUMLAH_PELANGI]);
}

/* ---------- Karakter anak ronda sahur ---------- */

#define TINGGI_ANAK 9

/* Pose 0: pemukul diangkat, kaki rapat */
static const char *poseAngkat[TINGGI_ANAK] = {
    "    _____        ",
    "   |_____|    |  ",
    "   ( ^ ^ )    |  ",
    "   (  o  )    o  ",
    "  __\\___/____/   ",
    " /  |:::|   [##] ",
    "o   |:::|   [##] ",
    "    |___|   [##] ",
    "    _| |_        "
};

/* Pose 1: pemukul mengenai kentongan, kaki melangkah */
static const char *posePukul[TINGGI_ANAK] = {
    "    _____        ",
    "   |_____|       ",
    "   ( > < )       ",
    "   (  O  )       ",
    "  __\\___/__      ",
    " /  |:::| \\=[##] ",
    "o   |:::|   [##] ",
    "    |___|   [##] ",
    "   _/   \\_       "
};

/* Gambar anak di posisi (x, y). Warna ditentukan per bagian tubuh. */
static void gambarAnak(int x, int y, int pose, int warnaPeci, int warnaBaju)
{
    const char **gambar = pose ? posePukul : poseAngkat;
    int baris, kolom;

    for (baris = 0; baris < TINGGI_ANAK; baris++) {
        /* Cari karakter pertama & terakhir yang bukan spasi.
           Spasi di antaranya ikut digambar supaya latar belakang
           (rumah) tidak tembus ke badan anak. */
        int awal = 0, akhir = (int)strlen(gambar[baris]) - 1;
        while (gambar[baris][awal] == ' ')
            awal++;
        while (akhir > awal && gambar[baris][akhir] == ' ')
            akhir--;

        for (kolom = awal; kolom <= akhir; kolom++) {
            char c = gambar[baris][kolom];
            int w;
            if (c == ' ') {
                titik(x + kolom, y + baris, ' ', W_DEFAULT);
                continue;
            }

            if (c == '#' || c == '[' || c == ']')
                w = W_COKLAT;                 /* kentongan */
            else if (baris <= 1)
                w = warnaPeci;                /* peci */
            else if (baris <= 3 && kolom <= 9)
                w = W_KUNING;                 /* wajah */
            else if (kolom >= 9)
                w = W_PUTIH;                  /* tangan & pemukul */
            else if (baris == 8)
                w = W_BIRU;                   /* kaki */
            else
                w = warnaBaju;                /* baju */

            titik(x + kolom, y + baris, c, w);
        }
    }
}

/* ---------- Latar belakang ---------- */

#define JUMLAH_BINTANG 24
static const int bintangX[JUMLAH_BINTANG] = {
     3, 11, 18, 26, 33, 41, 47, 55, 61, 66, 74, 78,
     7, 15, 22, 30, 37, 44, 51, 58, 64, 70, 1, 29 };
static const int bintangY[JUMLAH_BINTANG] = {
     2,  4,  1,  3,  5,  2,  4,  1,  5,  3,  6,  2,
     6,  7,  6,  7,  8,  7,  6,  8,  7,  8,  8,  1 };

static void gambarLatar(int frame)
{
    int i, x;

    /* Bintang berkelip: tiap bintang bergantian terang/redup */
    for (i = 0; i < JUMLAH_BINTANG; i++) {
        int kelip = (frame / 3 + i) % 4;
        if (kelip == 0)
            titik(bintangX[i], bintangY[i], '*', W_KUNING);
        else if (kelip == 1)
            titik(bintangX[i], bintangY[i], '+', W_PUTIH);
        else
            titik(bintangX[i], bintangY[i], '.', W_ABU);
    }

    /* Bulan sabit */
    tulis(68, 1, "  _..._", W_KUNING);
    tulis(68, 2, " /   .'", W_KUNING);
    tulis(68, 3, "|   (  ", W_KUNING);
    tulis(68, 4, " \\___'. ", W_KUNING);

    /* Rumah-rumah di kejauhan */
    tulis( 2, 15, "  /\\  ",   W_MERAH);
    tulis( 2, 16, " /__\\ ",   W_MERAH);
    tulis( 2, 17, " |[]| ",   W_COKLAT);
    tulis(30, 15, "   /\\   ", W_MERAH);
    tulis(30, 16, "  /  \\  ", W_MERAH);
    tulis(30, 17, " /____\\ ", W_MERAH);
    tulis(30, 18, " |[] []| ", W_COKLAT);
    tulis(58, 16, "  /\\  ",   W_MERAH);
    tulis(58, 17, " /__\\ ",   W_MERAH);
    tulis(58, 18, " |[]| ",   W_COKLAT);

    /* Masjid kecil dengan kubah */
    tulis(70, 13, "   _   ",  W_HIJAU);
    tulis(70, 14, "  (_)  ",  W_HIJAU);
    tulis(70, 15, " _|_|_ ",  W_HIJAU);
    tulis(70, 16, "|  _  |",  W_PUTIH);
    tulis(70, 17, "| | | |",  W_PUTIH);
    tulis(70, 18, "|_|_|_|",  W_PUTIH);

    /* Tanah */
    for (x = 0; x < LEBAR; x++)
        titik(x, TINGGI - 3, (x + frame) % 6 == 0 ? ',' : '_', W_HIJAU);
}

/* ---------- Mencetak buffer ke terminal ---------- */

static void tampilkan(void)
{
    int x, y, warnaSekarang = -1;

    printf("\033[H");  /* kursor ke pojok kiri atas */
    for (y = 0; y < TINGGI; y++) {
        for (x = 0; x < LEBAR; x++) {
            /* Kirim kode warna hanya jika warnanya berganti */
            if (warna[y][x] != warnaSekarang) {
                warnaSekarang = warna[y][x];
                fputs(kodeWarna[warnaSekarang], stdout);
            }
            putchar(layar[y][x]);
        }
        putchar('\n');
    }
    fputs(kodeWarna[W_DEFAULT], stdout);
    fflush(stdout);
}

int main(void)
{
    int frame = 0;
    int jedaFrame = 120;      /* milidetik antar frame */
    int jarakAnak = 30;       /* jarak antara anak pertama dan kedua */
    int lebarJalan = LEBAR + 20;

#ifdef _WIN32
    /* Aktifkan warna ANSI di Command Prompt / PowerShell Windows */
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode))
        SetConsoleMode(hOut, mode | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
#endif

    setvbuf(stdout, NULL, _IOFBF, 1 << 16);
    signal(SIGINT, berhenti);
    printf("\033[2J\033[?25l");   /* bersihkan layar & sembunyikan kursor */

    while (berjalan) {
        int pose1 = frame % 2;                      /* anak 1 & 2 bergantian memukul */
        int pose2 = !pose1;
        int x1 = frame % lebarJalan - 18;           /* posisi anak pertama */
        int x2 = (frame + jarakAnak) % lebarJalan - 18;  /* posisi anak kedua */
        int yAnak = TINGGI - 3 - TINGGI_ANAK;

        bersihkan();
        gambarLatar(frame);

        /* Judul dengan warna pelangi yang bergerak */
        tulisPelangi(22, 0, "~ SAHUR... SAHUR... BANGUN SAHUR! ~", frame);

        /* Saat mengangkat pemukul, anak sedikit melompat (y - 1) */
        gambarAnak(x1, yAnak - !pose1, pose1, W_MERAH, W_HIJAU);
        gambarAnak(x2, yAnak - !pose2, pose2, W_UNGU, W_CYAN);

        /* Tulisan "TUNG!" muncul di samping kentongan yang dipukul */
        if (pose1)
            tulisPelangi(x1 + 17, yAnak + 4, "TUNG!", frame);
        else
            tulisPelangi(x2 + 17, yAnak + 4, "TUNG!", frame + 3);

        tulis(24, TINGGI - 1, "(tekan Ctrl+C untuk berhenti)", W_ABU);

        tampilkan();
        tunggu(jedaFrame);
        frame++;
    }

    printf("\033[0m\033[?25h\nSelamat sahur! :)\n");
    fflush(stdout);
    return 0;
}
