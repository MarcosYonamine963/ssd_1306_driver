#ifndef SSD1306_H_
#define SSD1306_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef void (*i2c_write_data_array_t)(uint8_t address, uint8_t data[], uint16_t len);

typedef struct
{
    uint8_t height;
    uint8_t width;
    const uint8_t *image[10];
    int x_pos;
    int y_pos;
}Img_Type;

void ssd1306_init(i2c_write_data_array_t i2c_func);

void ssd1306_clear_buffer(uint8_t screen_buffer[][128]);
void ssd1306_print_buffer(uint8_t screen_buffer[][128]);
void ssd1306_update_buffer_bit(Img_Type img, uint8_t img_num, uint8_t screen_buffer[][128]);
void ssd1306_update_str_buffer_bit(short Ypos, short Xpos, int text_space, char str[], unsigned char screen_buffer[][128]);

void ssd1306_update_big_nbr(uint8_t number, uint8_t x_pos, uint8_t y_pos, uint8_t screen_buffer[][128]);
void ssd1306_update_big_nbrs(uint16_t number, uint8_t x_pos, uint8_t y_pos, uint8_t screen_buffer[][128]);

#ifdef __cplusplus
}
#endif

#endif /* SSD1306_H_ */
