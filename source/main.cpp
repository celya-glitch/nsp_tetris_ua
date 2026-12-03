#include <switch.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define W 10
#define H 20
#define BLOCK 30
#define OFF_X 490
#define OFF_Y 60

// Вбудований український піксельний шрифт 5x7
struct Glyph { const char* ch; u8 rows[7]; };
const Glyph FONT[] = {
    {"А",{0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}}, {"Б",{0x1F,0x10,0x1E,0x11,0x11,0x11,0x1E}},
    {"В",{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}}, {"Г",{0x1F,0x10,0x10,0x10,0x10,0x10,0x10}},
    {"Д",{0x06,0x0A,0x0A,0x0A,0x0A,0x1F,0x11}}, {"Е",{0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}},
    {"Є",{0x0E,0x11,0x10,0x1E,0x10,0x11,0x0E}}, {"Ж",{0x15,0x15,0x0E,0x04,0x0E,0x15,0x15}},
    {"З",{0x0E,0x11,0x01,0x06,0x01,0x11,0x0E}}, {"И",{0x11,0x11,0x13,0x15,0x19,0x11,0x11}},
    {"І",{0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}}, {"Ї",{0x0A,0x00,0x0E,0x04,0x04,0x04,0x0E}},
    {"Й",{0x0A,0x11,0x13,0x15,0x19,0x11,0x11}}, {"К",{0x11,0x12,0x14,0x18,0x14,0x12,0x11}},
    {"Л",{0x07,0x09,0x09,0x09,0x09,0x09,0x11}}, {"М",{0x11,0x1B,0x15,0x15,0x11,0x11,0x11}},
    {"Н",{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}}, {"О",{0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}},
    {"П",{0x1F,0x11,0x11,0x11,0x11,0x11,0x11}}, {"Р",{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}},
    {"С",{0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}}, {"Т",{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}},
    {"У",{0x11,0x11,0x11,0x0F,0x01,0x11,0x0E}}, {"Ф",{0x04,0x0E,0x15,0x15,0x0E,0x04,0x04}},
    {"Х",{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}}, {"Ц",{0x12,0x12,0x12,0x12,0x12,0x1F,0x01}},
    {"Ч",{0x11,0x11,0x11,0x0F,0x01,0x01,0x01}}, {"Ш",{0x15,0x15,0x15,0x15,0x15,0x15,0x1F}},
    {"Щ",{0x15,0x15,0x15,0x15,0x15,0x1F,0x01}}, {"Ь",{0x10,0x10,0x1E,0x11,0x11,0x11,0x1E}},
    {"Ю",{0x12,0x15,0x15,0x1D,0x15,0x15,0x12}}, {"Я",{0x0F,0x11,0x11,0x0F,0x05,0x09,0x11}},
    {"0",{0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}}, {"1",{0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}},
    {"2",{0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}}, {"3",{0x1F,0x02,0x04,0x02,0x01,0x11,0x0E}},
    {"4",{0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}}, {"5",{0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}},
    {"6",{0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}}, {"7",{0x1F,0x01,0x02,0x04,0x08,0x08,0x08}},
    {"8",{0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}}, {"9",{0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}},
    {":",{0x00,0x04,0x04,0x00,0x04,0x04,0x00}}, {"-",{0x00,0x00,0x00,0x1F,0x00,0x00,0x00}},
    {"+",{0x00,0x04,0x04,0x1F,0x04,0x04,0x00}}, {" ",{0,0,0,0,0,0,0}}
};

u32* fb;
u32 stride;

void rect(int x, int y, int w, int h, u32 col) {
    for (int j = y; j < y + h; j++) {
        if (j < 0 || j >= 720) continue;
        for (int i = x; i < x + w; i++) {
            if (i < 0 || i >= 1280) continue;
            fb[j * stride + i] = col;
        }
    }
}

void draw_text(int x, int y, const char* s, int scale, u32 col) {
    int cx = x;
    while (*s) {
        int len = ((*s & 0x80) == 0) ? 1 : 2;
        for (size_t g = 0; g < sizeof(FONT)/sizeof(Glyph); g++) {
            if (strncmp(s, FONT[g].ch, len) == 0) {
                for (int r = 0; r < 7; r++)
                    for (int c = 0; c < 5; c++)
                        if (FONT[g].rows[r] & (1 << (4 - c)))
                            rect(cx + c*scale, y + r*scale, scale, scale, col);
                break;
            }
        }
        cx += 6 * scale;
        s += len;
    }
}

const u8 SHAPES[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, // I
    {{0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}, // O
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, // T
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, // J
    {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, // L
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, // S
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}  // Z
};

// Кольори ABGR: Бірюзовий, Жовтий, Фіолетовий, Синій, Оранжевий, Зелений, Червоний
const u32 COLORS[8] = {
    0xFF1A1412, 0xFFFFFF00, 0xFF00FFFF, 0xFFFF00AA,
    0xFFFF5500, 0xFF0088FF, 0xFF44EE22, 0xFF3333FF
};

int grid[H][W] = {0};
u8 cur[4][4];
int cur_t, px, py, score = 0;
bool paused = false, game_over = false;

bool hit(u8 m[4][4], int nx, int ny) {
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            if (m[r][c]) {
                int gx = nx + c, gy = ny + r;
                if (gx < 0 || gx >= W || gy >= H) return true;
                if (gy >= 0 && grid[gy][gx]) return true;
            }
    return false;
}

void spawn() {
    cur_t = (rand() % 7) + 1;
    memcpy(cur, SHAPES[cur_t - 1], 16);
    px = 3; py = 0;
    if (hit(cur, px, py)) game_over = true;
}

void rotate() {
    u8 tmp[4][4] = {0};
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            tmp[c][3 - r] = cur[r][c];
    if (!hit(tmp, px, py)) memcpy(cur, tmp, 16);
}

void lock_piece() {
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            if (cur[r][c] && py + r >= 0) grid[py + r][px + c] = cur_t;

    for (int r = H - 1; r >= 0; r--) {
        bool full = true;
        for (int c = 0; c < W; c++) if (!grid[r][c]) full = false;
        if (full) {
            score += 100;
            for (int k = r; k > 0; k--) memcpy(grid[k], grid[k - 1], sizeof(grid[0]));
            memset(grid[0], 0, sizeof(grid[0]));
            r++;
        }
    }
    spawn();
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    Framebuffer fbuf;
    framebufferCreate(&fbuf, nwindowGetDefault(), 1280, 720, PIXEL_FORMAT_RGBA_8888, 2);
    framebufferMakeLinear(&fbuf);

    spawn();
    int timer = 0;

    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);
        u64 kHeld = padGetButtons(&pad);

        if (kDown & HidNpadButton_Plus) break; // Вихід у меню Switch
        if (kDown & HidNpadButton_Minus) paused = !paused; // Пауза

        if (game_over) {
            if (kDown & HidNpadButton_A) {
                memset(grid, 0, sizeof(grid));
                score = 0; game_over = false; spawn();
            }
        } else if (!paused) {
            if (kDown & HidNpadButton_AnyLeft && !hit(cur, px - 1, py)) px--;
            if (kDown & HidNpadButton_AnyRight && !hit(cur, px + 1, py)) px++;
            if ((kDown & HidNpadButton_A || kDown & HidNpadButton_AnyUp)) rotate();
            if (kDown & HidNpadButton_B) { while (!hit(cur, px, py + 1)) py++; lock_piece(); }

            int speed = (kHeld & HidNpadButton_AnyDown) ? 4 : 25;
            if (++timer >= speed) {
                timer = 0;
                if (!hit(cur, px, py + 1)) py++;
                else lock_piece();
            }
        }

        u32 s_bytes;
        fb = (u32*)framebufferBegin(&fbuf, &s_bytes);
        stride = s_bytes / 4;

        // Темно-синій фон
        rect(0, 0, 1280, 720, 0xFF281810);
        // Рамка ігрового поля
        rect(OFF_X - 4, OFF_Y - 4, W * BLOCK + 8, H * BLOCK + 8, 0xFFFFFFFF);
        rect(OFF_X, OFF_Y, W * BLOCK, H * BLOCK, COLORS[0]);

        // Сітка та впалі блоки
        for (int r = 0; r < H; r++)
            for (int c = 0; c < W; c++)
                if (grid[r][c])
                    rect(OFF_X + c*BLOCK + 1, OFF_Y + r*BLOCK + 1, BLOCK - 2, BLOCK - 2, COLORS[grid[r][c]]);

        // Поточна фігура
        if (!game_over)
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++)
                    if (cur[r][c])
                        rect(OFF_X + (px+c)*BLOCK + 1, OFF_Y + (py+r)*BLOCK + 1, BLOCK - 2, BLOCK - 2, COLORS[cur_t]);

        // Український інтерфейс праворуч
        draw_text(830, 80, "МІЙ ТЕТРІС", 4, 0xFF00FFFF);
        draw_text(830, 160, "РАХУНОК:", 3, 0xFFFFFFFF);

        char buf[32];
        int tmp = score, idx = 0;
        if (tmp == 0) buf[idx++] = '0';
        else {
            char rev[16]; int r_i = 0;
            while (tmp > 0) { rev[r_i++] = '0' + (tmp % 10); tmp /= 10; }
            while (r_i > 0) buf[idx++] = rev[--r_i];
        }
        buf[idx] = 0;
        draw_text(830, 200, buf, 4, 0xFF44EE22);

        draw_text(830, 320, "КЕРУВАННЯ:", 2, 0xFFAAAAAA);
        draw_text(830, 355, "СТРІЛКИ - РУХ", 2, 0xFFFFFFFF);
        draw_text(830, 385, "А - ПОВОРОТ", 2, 0xFFFFFFFF);
        draw_text(830, 415, "В - СКИНУТИ", 2, 0xFFFFFFFF);
        draw_text(830, 445, "- ПАУЗА", 2, 0xFFFFFFFF);
        draw_text(830, 475, "+ ВИХІД", 2, 0xFFFFFFFF);

        if (paused) {
            rect(OFF_X + 30, 310, 240, 70, 0xFF000000);
            draw_text(OFF_X + 75, 330, "ПАУЗА", 4, 0xFF00FFFF);
        }
        if (game_over) {
            rect(OFF_X + 10, 290, 280, 110, 0xFF000000);
            draw_text(OFF_X + 30, 310, "КІНЕЦЬ ГРИ", 3, 0xFF3333FF);
            draw_text(OFF_X + 45, 355, "А - ЩЕ РАЗ", 2, 0xFFFFFFFF);
        }

        framebufferEnd(&fbuf);
    }

    framebufferClose(&fbuf);
    return 0;
}
