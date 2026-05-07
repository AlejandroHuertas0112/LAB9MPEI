#ifndef SSD1306_H
#define SSD1306_H

#include "main.h"
#include <string.h>
#include "font5x7.h"

#define OLED_ADDR   (0x3C << 1)
#define OLED_WIDTH  128
#define OLED_HEIGHT 64

extern I2C_HandleTypeDef hi2c1;

void ssd1306_init(void);
void ssd1306_update(void);
void ssd1306_clear(void);
void ssd1306_draw_pixel(int x, int y);
void ssd1306_draw_char(int x, int y, char c);
void ssd1306_draw_string(int x, int y, char *str);
void ssd1306_draw_line(int x0, int y0, int x1, int y1);
void ssd1306_draw_circle(int cx, int cy, int r);
void ssd1306_draw_face_neutral(void);
void ssd1306_draw_face_fight(void);
void ssd1306_draw_face_pain(void);

#endif // SSD1306_H