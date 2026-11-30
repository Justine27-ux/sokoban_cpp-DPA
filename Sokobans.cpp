#include <ncurses.h>
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;

const int TINGGI_PETA = 14;
const int LEBAR_PETA = 30;
const int MAKS_LEVEL = 99;
const char SIMBOL_PEMAIN = '@';

// Definisi variabel global - justine
char petaSekarang[TINGGI_PETA][LEBAR_PETA + 1];
string namaLevel;
string pesanError;
int pemainX, pemainY;
int jumlahKotak = 0;
int levelAktif = 0;
int totalLevel = 0;
int langkahLevel = 0;
int totalLangkah = 0;

string namaFileLevel(int levelKe) {
    return "levels/level" + to_string(levelKe + 1) + ".txt";
}

void hapusKarakterR(string &baris) {
    if (!baris.empty() && baris[baris.length() - 1] == '\r') {
        baris.erase(baris.length() - 1);
    }
}

int hitungLevel() {
    int banyak = 0;
    ifstream berkas;

    while (banyak < MAKS_LEVEL) {
        berkas.open(namaFileLevel(banyak));
        if (!berkas.is_open()) {
            break;
        }
        berkas.close();
        berkas.clear();
        banyak++;
    }
    return banyak;
}

bool muatLevel(int levelKe) {
    string namaBerkas = namaFileLevel(levelKe);
    ifstream berkas(namaBerkas);

    if (!berkas.is_open()) {
        pesanError = "Gagal membuka file" + namaBerkas;
        return false;
    }

    for (int y = 0; y < TINGGI_PETA; y++) {
        for (int x = 0; x < LEBAR_PETA; x++) {
            petaSekarang[y][x] = ' ';
        }petaSekarang[y][LEBAR_PETA] = '\0';
    }

    getline(berkas, namaLevel);
    hapusKarakterR(namaLevel);
    if (namaLevel.empty()) {
        namaLevel = "Tanpa Nama";
    }

    jumlahKotak = 0;
    langkahLevel = 0;
    pemainX = -1;
    pemainY = -1;
    int jumlahTarget = 0;
    int y = 0;
    int nomorBaris = 1;
    string baris;

    while (getline(berkas, baris)) {
        nomorBaris++;
        hapusKarakterR(baris);

        if (baris.empty()) {
            continue;
        }

        if (y >= TINGGI_PETA) {
            pesanError = namaBerkas + ": peta lebih dari " + to_string(TINGGI_PETA) + " baris";
            berkas.close();
            return false;
        }

        if ((int)baris.length() > LEBAR_PETA) {
            pesanError = namaBerkas + " baris " + to_string(nomorBaris) + ": lebih dari " + to_string(LEBAR_PETA) + "kolom";
            berkas.close();
            return false;
        }
        
        for (int x = 0; x < (int)baris.length(); x++) {
            char huruf = baris[x];

            if (huruf != '#' && huruf != ' ' && huruf != 'P' && huruf != 'B' && huruf != '.' && huruf != '+' && huruf != '*') {
                pesanError = namaBerkas + " baris " + to_string(nomorBaris) + ": simbol '" + string(1, huruf) + "' tidak dikenal";
                berkas.close();
                return false; 
            }

            petaSekarang[y][x] = huruf;

            if (huruf == 'P' || huruf == '+') {
                if (pemainX != -1) {
                    pesanError = namaBerkas + ": pemain lebih dari satu";
                    berkas.close();
                    return false;
                }
                pemainY = y;
                pemainX = x;
            }
            if (huruf == 'B' || huruf == '*') {
                jumlahKotak++;
            }
            if (huruf == '.' || huruf == '+' || huruf == '*') {
                jumlahTarget++;
            }
        }
        y++;
    }
    berkas.close();

    if (pemainX == -1) {
        pesanError = namaBerkas + ": tidak ada pemain (P)";
        return false;
    }
    if (jumlahKotak == 0) {
        pesanError = namaBerkas + ": tidak ada kotak (B)";
        return false;
    }
    if (jumlahKotak != jumlahTarget) {
        pesanError = namaBerkas + ": jumlah kotak (" + to_string(jumlahKotak) +") tidak sama dengan jumlah target (" + to_string(jumlahTarget) + ")";
        return false;
    }
    return true;
}

//
bool diDalamPeta(int x, int y) {
    return x >= 0 && x < LEBAR_PETA && y >= 0 && y < TINGGI_PETA;
}

int hitungKotakPas() {
    int pas = 0;
    for (int y = 0; y < TINGGI_PETA; y++) {
        for (int x = 0; x < LEBAR_PETA; x++) {
            if (petaSekarang[y][x] == '*') {
                pas++;
            }
        }
    }
    return pas;
}

bool cekMenang() {
    for (int y = 0; y < TINGGI_PETA; y++) {
        for (int x = 0; x < LEBAR_PETA; x++) {
            if (petaSekarang[y][x] == 'B') {
                return false;
            }
        }
    }
    return true;
}

void gerakPemain(int dy, int dx) {
    int tujuanX = pemainX + dx;
    int tujuanY = pemainY + dy;

    if (!diDalamPeta(tujuanX, tujuanY)) {
        return;
    }
    if (petaSekarang[tujuanY][tujuanX] == '#') {
        return;
    }

    if (petaSekarang[tujuanY][tujuanX] == 'B' || petaSekarang[tujuanY][tujuanX] == '*') {
        int dorongX = tujuanX + dx;
        int dorongY = tujuanY + dy;

        if (!diDalamPeta(dorongX, dorongY)) {
            return;
        }

        if (petaSekarang[dorongY][dorongX] == ' ' || petaSekarang[dorongY][dorongX] == '.') {
            if (petaSekarang[dorongY][dorongX] == '.') {
                petaSekarang[dorongY][dorongX] = '*';
            } else {
                petaSekarang[dorongY][dorongX] = 'B';
            }

            if (petaSekarang[tujuanY][tujuanX] == '*') {
                petaSekarang[tujuanY][tujuanX] = '.';
            } else {
                petaSekarang[tujuanY][tujuanX] = ' ';
            }
        } else {
            return;
        }
    }

    if (petaSekarang[pemainY][pemainX] == '+') {
        petaSekarang[pemainY][pemainX] = '.';
    } else {
        petaSekarang[pemainY][pemainX] = ' ';
    }

    if (petaSekarang[tujuanY][tujuanX] == '.') {
        petaSekarang[tujuanY][tujuanX] = '+';
    } else {
        petaSekarang[tujuanY][tujuanX] = 'P';
    }

    pemainY = tujuanY;
    pemainX = tujuanX;
    langkahLevel++;
    totalLangkah++;
}

//
void gambarGame(){
    clear();

    attron(COLOR_PAIR(1));
    mvprintw(1, 4, "===== GAME SOKOBAN =====");
    attroff(COLOR_PAIR(1));

    mvprintw(2, 4, "Level %d dari %d : %s", levelAktif + 1, totalLevel, namaLevel.c_str());
    mvprintw(3, 4, "Panah = bergerak | r = ulang level | q = keluar");

    for(int y = 0; y < TINGGI_PETA; y++){
        move(5 + y, 4);
        for(int x = 0; x < LEBAR_PETA; x++){
            char huruf = petaSekarang[y][x];

            if (huruf == '#'){
                attron(COLOR_PAIR(1));
                printw("#");
                attroff(COLOR_PAIR(1));
            } else if (huruf == 'P' || huruf == '+'){
                attron(COLOR_PAIR(2) | A_BOLD);
                addch(SIMBOL_PEMAIN);
                attroff(COLOR_PAIR(2) | A_BOLD);
            } else if (huruf == 'B'){
                attron(COLOR_PAIR(3));
                printw("B");
                attroff(COLOR_PAIR(3));
            } else if (huruf == '*'){
                attron(COLOR_PAIR(4));
                printw("O");
                attroff(COLOR_PAIR(4));
            } else if (huruf == '.'){
                attron(COLOR_PAIR(5));
                printw(".");
                attroff(COLOR_PAIR(5));
            } else {
                printw(" ");
            }
        }
    }

    mvprintw(20, 4, "Langkah: %d        Kotak di target: %d/%d", langkahLevel, hitungKotakPas(), jumlahKotak);
    mvprintw(21, 4, "%c = pemain | B = kotak | . = target | O = kotak sudah ditarget", SIMBOL_PEMAIN);

    refresh();
}
int main() {
    totalLevel = hitungLevel();
    if (totalLevel == 0) {
        printf("Tidak ada file level ditemukan.\n");
        printf("Pastikan folder 'levels' berisi level1.txt dan program dijalankan dari folder yang sama.\n");
        return 1;
    }
    for (int i = 0; i < totalLevel; i++) {
        if (!muatLevel(i)) {
            printf("Error: %s\n", pesanError.c_str());
            return 1;
        }
    }
    muatLevel(levelAktif);

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (LINES < 24 || COLS < 70) {
        endwin();
        printf("Terminal terlalu kecil! Minimal 70 kolom x 24 baris.\n");
        printf("Ukuran sekarang: %d kolom x %d baris.\n", COLS, LINES);
        return 1;
    }

    if(has_colors()){
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
        init_pair(3, COLOR_RED, COLOR_BLACK);
        init_pair(4, COLOR_GREEN, COLOR_BLACK);
        init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
    }

    bool sedangMain = true;

    while(sedangMain){
        gambarGame();

        if(cekMenang()){
            attron(COLOR_PAIR(4));
            if(levelAktif < totalLevel - 1){
                mvprintw(23, 4, "LEVEL SELESAI! Tekan tombola apa saja");
                attroff(COLOR_PAIR(4));
                refresh();
                flushinp();
                getch();
                levelAktif++;
                muatLevel(levelAktif);
            } else {
                mvprintw(23, 4, "SELAMAT! Semua level selesai");
                attroff(COLOR_PAIR(4));
                refresh();
                flushinp();
                getch();
                sedangMain = false;
            }
            continue;
        }
        
        int tombol = getch();
        switch(tombol){
            case KEY_UP:
                gerakPemain(-1, 0);
                break;
            case KEY_DOWN:
                gerakPemain(1, 0);
                break;
            case KEY_LEFT:
                gerakPemain(0, -1);
                break;
            case KEY_RIGHT:
                gerakPemain(0, 1);
                break;
            case 'r':
            case 'R':
                muatLevel(levelAktif);
                break;
            case 'q':
            case 'Q':
                sedangMain = false;
                break;
        }
    }

    endwin();
    return 0;
}
