#include "ssd1306.h"

uint8_t oled_buffer[1024];

void ssd1306_init(void) {
    HAL_Delay(100);

    uint8_t init_cmds[] = {
        0x00,
        0xAE,
        0xD5, 0x80,
        0xA8, 0x3F,
        0xD3, 0x00,
        0x40,
        0xA1,
        0xC8,
        0xDA, 0x12,
        0x81, 0x7F,
        0xA4,
        0xA6,
        0x20, 0x00,
        0xAF
    };

    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, init_cmds,
                             sizeof(init_cmds), HAL_MAX_DELAY);
}

void ssd1306_clear(void) {
    memset(oled_buffer, 0, sizeof(oled_buffer));
}

void ssd1306_update(void) {
    for (uint8_t page = 0; page < 8; page++) {
        uint8_t cmd[] = {
            0x00,
            (uint8_t)(0xB0 + page),
            0x00,
            0x10
        };
        HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, cmd,
                                 sizeof(cmd), HAL_MAX_DELAY);

        uint8_t data[129];
        data[0] = 0x40;
        memcpy(&data[1], &oled_buffer[page * 128], 128);
        HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, data,
                                 sizeof(data), HAL_MAX_DELAY);
    }
}

void ssd1306_draw_pixel(int x, int y) {
    if (x < 0 || x >= 128 || y < 0 || y >= 64) return;
    int page = y / 8;
    int bit  = y % 8;
    oled_buffer[page * 128 + x] |= (1 << bit);
}

void ssd1306_draw_char(int x, int y, char c) {
    if (c < 32 || c > 126) return;
    for (int i = 0; i < 5; i++) {
        oled_buffer[(y / 8) * 128 + x + i] = font5x7[c - 32][i];
    }
}

void ssd1306_draw_string(int x, int y, char *str) {
    while (*str) {
        ssd1306_draw_char(x, y, *str);
        x += 6;
        str++;
    }
}

void ssd1306_draw_line(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (1) {
        ssd1306_draw_pixel(x0, y0);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void ssd1306_draw_circle(int cx, int cy, int r) {
    int x = 0, y = r, d = 3 - 2 * r;
    while (x <= y) {
        ssd1306_draw_pixel(cx+x, cy+y); ssd1306_draw_pixel(cx-x, cy+y);
        ssd1306_draw_pixel(cx+x, cy-y); ssd1306_draw_pixel(cx-x, cy-y);
        ssd1306_draw_pixel(cx+y, cy+x); ssd1306_draw_pixel(cx-y, cy+x);
        ssd1306_draw_pixel(cx+y, cy-x); ssd1306_draw_pixel(cx-y, cy-x);
        if (d < 0) d += 4*x + 6;
        else { d += 4*(x-y) + 10; y--; }
        x++;
    }
}

// Cara neutra
void ssd1306_draw_face_neutral(void) {
    ssd1306_draw_circle(64, 32, 28);

    ssd1306_draw_circle(52, 24, 4);
    ssd1306_draw_circle(76, 24, 4);

    ssd1306_draw_line(50, 44, 78, 44);
}

// Cara de lucha
void ssd1306_draw_face_fight(void) {
    ssd1306_draw_circle(64, 32, 28);

    ssd1306_draw_circle(52, 26, 4);
    ssd1306_draw_circle(76, 26, 4);
    ssd1306_draw_line(46, 20, 58, 24);
    ssd1306_draw_line(70, 24, 82, 20);

    ssd1306_draw_line(50, 44, 78, 44);
    ssd1306_draw_line(55, 44, 55, 48);
    ssd1306_draw_line(64, 44, 64, 48);
    ssd1306_draw_line(73, 44, 73, 48);
}

// Cara de dolor
void ssd1306_draw_face_pain(void) {
    ssd1306_draw_circle(64, 32, 28);

    ssd1306_draw_line(48, 21, 56, 29);
    ssd1306_draw_line(56, 21, 48, 29);
    ssd1306_draw_line(72, 21, 80, 29);
    ssd1306_draw_line(80, 21, 72, 29);

    ssd1306_draw_line(50, 47, 57, 44);
    ssd1306_draw_line(57, 44, 71, 44);
    ssd1306_draw_line(71, 44, 78, 47);
}