#include "ssd1306.h"

#define SSD1306_ADDRESS 0x78

#define CTRL_BYTE_CMD   0X00
#define CTRL_BYTE_DATA  0x40

static i2c_write_data_array_t i2c_write_data_array = 0;


//==========   PRIVATE FUCNTIONS   =================//

static void ssd1306_cmd_1byte(uint8_t data)
{
    uint8_t data_arr[] = {CTRL_BYTE_CMD, data};
    i2c_write_data_array(SSD1306_ADDRESS, data_arr, 2);
}

static void ssd1306_cmd_2byte(uint8_t data[])
{
    uint8_t data_arr[] = {CTRL_BYTE_CMD, data[0], data[1]};
    i2c_write_data_array(SSD1306_ADDRESS, data_arr, 3);
}

static void ssd1306_data(uint8_t data)
{
    uint8_t data_arr[] = {CTRL_BYTE_DATA, data};
    i2c_write_data_array(SSD1306_ADDRESS, data_arr, 2);
}

static void ssd1306_pos(uint8_t ypos, uint8_t xpos)
{
    ssd1306_cmd_1byte(0x00 + (0x0F & xpos));
    ssd1306_cmd_1byte(0x10 + (0x0F & xpos>>4));
    ssd1306_cmd_1byte(0xB0 + (0x0F & ypos));
}


static void ssd1306_print(char str[])
{
    uint16_t i = 0, j;

    while(str[i])
    {
        for(j = 0; j < 5; j++)
        {
            ssd1306_data(ASCII[str[i]-0x20][j]);
        }

        i++;
    }

}


//===========   PUBLIC FUNCTIONS   ====================//


void ssd1306_message(uint8_t ypos, uint8_t xpos, char str[])
{
    ssd1306_pos(ypos, xpos);
    ssd1306_print(str);
}

void ssd1306_blank(void)
{
    ssd1306_pos(0, 0);

    for(uint16_t i = 0; i < 8; i++)
    {
        for(uint16_t j = 0; j < 128; j++)
        {
            ssd1306_data(0x00);
        }
    }

    ssd1306_pos(0, 0);

}


void ssd1306_init(i2c_write_data_array_t i2c_func)
{
    i2c_write_data_array = i2c_func;

    uint8_t cmd[] = {0xA8, 0x3F};
    ssd1306_cmd_2byte(cmd);

    cmd[0] = 0xD3;
    cmd[1] = 0x00;
    ssd1306_cmd_2byte(cmd); // Set display offset

    ssd1306_cmd_1byte(0x40); // Set display start line
    ssd1306_cmd_1byte(0xA1); // Set segment re-map. A0 or A1

    ssd1306_cmd_1byte(0xC8); // Set COM output scan direction. C0 or C8

    cmd[0] = 0xDA;
    cmd[1] = 0x12; // ? why 0x12 and not 0x02?
    ssd1306_cmd_2byte(cmd); // Set COM pins hardware configuration

    cmd[0] = 0x81;
    cmd[1] = 0x7F;
    ssd1306_cmd_2byte(cmd); // Set contrast control

    ssd1306_cmd_1byte(0xA4); // Disable Entire Display ON

    ssd1306_cmd_1byte(0xA6); // Set Normal Display

    cmd[0] = 0xD5;
    cmd[1] = 0x80;
    ssd1306_cmd_2byte(cmd); // Set Osc Frequency

    cmd[0] = 0x8D;
    cmd[1] = 0x14;
    ssd1306_cmd_2byte(cmd); // Enable charge pump regulator

    ssd1306_cmd_1byte(0xAF); // Display ON

    cmd[0] = 0x20;
    cmd[1] = 0x10;
    ssd1306_cmd_2byte(cmd); // Verify this!!!

}















