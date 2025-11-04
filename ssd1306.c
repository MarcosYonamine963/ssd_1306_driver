#include "ssd1306.h"
#include "big_numbers.h"

#define SSD1306_ADDRESS 0x78

#define CTRL_BYTE_CMD   0X00
#define CTRL_BYTE_DATA  0x40

// got from https://playground.arduino.cc/Code/PCD8544/
static const char ASCII[][5] =
{
 {0x00, 0x00, 0x00, 0x00, 0x00} // 20
,{0x00, 0x00, 0x5f, 0x00, 0x00} // 21 !
,{0x00, 0x07, 0x00, 0x07, 0x00} // 22 "
,{0x14, 0x7f, 0x14, 0x7f, 0x14} // 23 #
,{0x24, 0x2a, 0x7f, 0x2a, 0x12} // 24 $
,{0x23, 0x13, 0x08, 0x64, 0x62} // 25 %
,{0x36, 0x49, 0x55, 0x22, 0x50} // 26 &
,{0x00, 0x05, 0x03, 0x00, 0x00} // 27 '
,{0x00, 0x1c, 0x22, 0x41, 0x00} // 28 (
,{0x00, 0x41, 0x22, 0x1c, 0x00} // 29 )
,{0x14, 0x08, 0x3e, 0x08, 0x14} // 2a *
,{0x08, 0x08, 0x3e, 0x08, 0x08} // 2b +
,{0x00, 0x50, 0x30, 0x00, 0x00} // 2c ,
,{0x08, 0x08, 0x08, 0x08, 0x08} // 2d -
,{0x00, 0x60, 0x60, 0x00, 0x00} // 2e .
,{0x20, 0x10, 0x08, 0x04, 0x02} // 2f /
,{0x3e, 0x51, 0x49, 0x45, 0x3e} // 30 0
,{0x00, 0x42, 0x7f, 0x40, 0x00} // 31 1
,{0x42, 0x61, 0x51, 0x49, 0x46} // 32 2
,{0x21, 0x41, 0x45, 0x4b, 0x31} // 33 3
,{0x18, 0x14, 0x12, 0x7f, 0x10} // 34 4
,{0x27, 0x45, 0x45, 0x45, 0x39} // 35 5
,{0x3c, 0x4a, 0x49, 0x49, 0x30} // 36 6
,{0x01, 0x71, 0x09, 0x05, 0x03} // 37 7
,{0x36, 0x49, 0x49, 0x49, 0x36} // 38 8
,{0x06, 0x49, 0x49, 0x29, 0x1e} // 39 9
,{0x00, 0x36, 0x36, 0x00, 0x00} // 3a :
,{0x00, 0x56, 0x36, 0x00, 0x00} // 3b ;
,{0x08, 0x14, 0x22, 0x41, 0x00} // 3c <
,{0x14, 0x14, 0x14, 0x14, 0x14} // 3d =
,{0x00, 0x41, 0x22, 0x14, 0x08} // 3e >
,{0x02, 0x01, 0x51, 0x09, 0x06} // 3f ?
,{0x32, 0x49, 0x79, 0x41, 0x3e} // 40 @
,{0x7e, 0x11, 0x11, 0x11, 0x7e} // 41 A
,{0x7f, 0x49, 0x49, 0x49, 0x36} // 42 B
,{0x3e, 0x41, 0x41, 0x41, 0x22} // 43 C
,{0x7f, 0x41, 0x41, 0x22, 0x1c} // 44 D
,{0x7f, 0x49, 0x49, 0x49, 0x41} // 45 E
,{0x7f, 0x09, 0x09, 0x09, 0x01} // 46 F
,{0x3e, 0x41, 0x49, 0x49, 0x7a} // 47 G
,{0x7f, 0x08, 0x08, 0x08, 0x7f} // 48 H
,{0x00, 0x41, 0x7f, 0x41, 0x00} // 49 I
,{0x20, 0x40, 0x41, 0x3f, 0x01} // 4a J
,{0x7f, 0x08, 0x14, 0x22, 0x41} // 4b K
,{0x7f, 0x40, 0x40, 0x40, 0x40} // 4c L
,{0x7f, 0x02, 0x0c, 0x02, 0x7f} // 4d M
,{0x7f, 0x04, 0x08, 0x10, 0x7f} // 4e N
,{0x3e, 0x41, 0x41, 0x41, 0x3e} // 4f O
,{0x7f, 0x09, 0x09, 0x09, 0x06} // 50 P
,{0x3e, 0x41, 0x51, 0x21, 0x5e} // 51 Q
,{0x7f, 0x09, 0x19, 0x29, 0x46} // 52 R
,{0x46, 0x49, 0x49, 0x49, 0x31} // 53 S
,{0x01, 0x01, 0x7f, 0x01, 0x01} // 54 T
,{0x3f, 0x40, 0x40, 0x40, 0x3f} // 55 U
,{0x1f, 0x20, 0x40, 0x20, 0x1f} // 56 V
,{0x3f, 0x40, 0x38, 0x40, 0x3f} // 57 W
,{0x63, 0x14, 0x08, 0x14, 0x63} // 58 X
,{0x07, 0x08, 0x70, 0x08, 0x07} // 59 Y
,{0x61, 0x51, 0x49, 0x45, 0x43} // 5a Z
,{0x00, 0x7f, 0x41, 0x41, 0x00} // 5b [
,{0x02, 0x04, 0x08, 0x10, 0x20} // 5c ¥
,{0x00, 0x41, 0x41, 0x7f, 0x00} // 5d ]
,{0x04, 0x02, 0x01, 0x02, 0x04} // 5e ^
,{0x40, 0x40, 0x40, 0x40, 0x40} // 5f _
,{0x00, 0x01, 0x02, 0x04, 0x00} // 60 `
,{0x20, 0x54, 0x54, 0x54, 0x78} // 61 a
,{0x7f, 0x48, 0x44, 0x44, 0x38} // 62 b
,{0x38, 0x44, 0x44, 0x44, 0x20} // 63 c
,{0x38, 0x44, 0x44, 0x48, 0x7f} // 64 d
,{0x38, 0x54, 0x54, 0x54, 0x18} // 65 e
,{0x08, 0x7e, 0x09, 0x01, 0x02} // 66 f
,{0x0c, 0x52, 0x52, 0x52, 0x3e} // 67 g
,{0x7f, 0x08, 0x04, 0x04, 0x78} // 68 h
,{0x00, 0x44, 0x7d, 0x40, 0x00} // 69 i
,{0x20, 0x40, 0x44, 0x3d, 0x00} // 6a j
,{0x7f, 0x10, 0x28, 0x44, 0x00} // 6b k
,{0x00, 0x41, 0x7f, 0x40, 0x00} // 6c l
,{0x7c, 0x04, 0x18, 0x04, 0x78} // 6d m
,{0x7c, 0x08, 0x04, 0x04, 0x78} // 6e n
,{0x38, 0x44, 0x44, 0x44, 0x38} // 6f o
,{0x7c, 0x14, 0x14, 0x14, 0x08} // 70 p
,{0x08, 0x14, 0x14, 0x18, 0x7c} // 71 q
,{0x7c, 0x08, 0x04, 0x04, 0x08} // 72 r
,{0x48, 0x54, 0x54, 0x54, 0x20} // 73 s
,{0x04, 0x3f, 0x44, 0x40, 0x20} // 74 t
,{0x3c, 0x40, 0x40, 0x20, 0x7c} // 75 u
,{0x1c, 0x20, 0x40, 0x20, 0x1c} // 76 v
,{0x3c, 0x40, 0x30, 0x40, 0x3c} // 77 w
,{0x44, 0x28, 0x10, 0x28, 0x44} // 78 x
,{0x0c, 0x50, 0x50, 0x50, 0x3c} // 79 y
,{0x44, 0x64, 0x54, 0x4c, 0x44} // 7a z
,{0x00, 0x08, 0x36, 0x41, 0x00} // 7b {
,{0x00, 0x00, 0x7f, 0x00, 0x00} // 7c |
,{0x00, 0x41, 0x36, 0x08, 0x00} // 7d }
,{0x10, 0x08, 0x08, 0x10, 0x08} // 7e ?
,{0x78, 0x46, 0x41, 0x46, 0x78} // 7f ?
};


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

//===========   PUBLIC FUNCTIONS   ====================//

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
}// end ssd1306_init

void ssd1306_clear_buffer(uint8_t screen_buffer[][128])
{
    uint8_t i, j;

    for(i = 0; i < 8; i++)
    {
        for(j = 0; j < 128; j++)
        {
            screen_buffer[i][j] = 0;
        }
    }
}// end clear_buffer

//void print_buffer(uint8_t screen_buffer[][128])
//{
//    ssd1306_pos(0, 0);
//
//    uint8_t i, j;
//    for(i = 0; i < 8; i++)
//    {
//        for(j = 0; j < 128; j++)
//        {
//            ssd1306_data(screen_buffer[i][j]);
//        }
//    }
//}

//void print_buffer(uint8_t screen_buffer[][128])
//{
//    for (uint8_t page = 0; page < 8; page++)
//    {
//        ssd1306_cmd_1byte(0xB0 + page);    // Page address
//        ssd1306_cmd_1byte(0x00);           // Lower column start address
//        ssd1306_cmd_1byte(0x10);           // Higher column start address
//
//        // temporary buffer: 1 control byte + 128 bytes of the page
//        uint8_t data_arr[1 + 128];
//        data_arr[0] = CTRL_BYTE_DATA;
//
//        for (uint8_t col = 0; col < 128; col++)
//            data_arr[1 + col] = screen_buffer[page][col];
//
//        // send all at once
//        i2c_write_data_array(SSD1306_ADDRESS, data_arr, sizeof(data_arr));
//    }
//}

//void print_buffer(uint8_t screen_buffer[][128])
//{
//    uint8_t data_arr[1 + 8*128];
//    data_arr[0] = CTRL_BYTE_DATA;
//
//    // Copy buffer to transmission area
//    for (uint16_t i = 0; i < 8 * 128; i++)
//        data_arr[1 + i] = ((uint8_t*)screen_buffer)[i];
//
//    // Set cursor at top left edge
//    ssd1306_cmd_1byte(0x21); // Set column address
//    ssd1306_cmd_1byte(0x00);
//    ssd1306_cmd_1byte(0x7F);
//    ssd1306_cmd_1byte(0x22); // Set page address
//    ssd1306_cmd_1byte(0x00);
//    ssd1306_cmd_1byte(0x07);
//
//    // send all at once
//    i2c_write_data_array(SSD1306_ADDRESS, data_arr, sizeof(data_arr));
//}

void ssd1306_print_buffer(uint8_t screen_buffer[][128])
{
    uint8_t header_cmd[] = {
        CTRL_BYTE_CMD,                  // Control byte for Command
        0x21, 0x00, 0x7F,               // Set column address 0-127
        0x22, 0x00, 0x07                // Set page address 0-7
    };

    i2c_write_data_array(SSD1306_ADDRESS, header_cmd, sizeof(header_cmd));

    // buffer to send (1 control byte + 1024 data bytes)
    uint8_t data_arr[1 + 8*128];
    data_arr[0] = CTRL_BYTE_DATA;

    // Copy screen buffer content to array
    for(uint16_t i = 0; i < 8*128; i++)
    {
        data_arr[1+i] = ((uint8_t*)screen_buffer)[i];
    }

    // send all at once
    i2c_write_data_array(SSD1306_ADDRESS, data_arr, sizeof(data_arr));
}// end print_buffer

//void ssd1306_update_buffer(Img_Type img, uint8_t img_num, uint8_t screen_buffer[][128])
//{
//    uint8_t x_dir, y_dir, endx, endy;
//
//    uint16_t cnt;
//
//    if( (img.width+img.x_pos) > 128)
//    {
//        endx = 127;
//    }
//    else
//    {
//        endx = img.width+img.x_pos-1;
//    }
//
//    if( (img.height+img.y_pos) > 8)
//    {
//        endy = 7;
//    }
//    else
//    {
//        endy = img.height+img.y_pos-1;
//    }
//
//    cnt = 0;
//
//    for(y_dir = img.y_pos; y_dir <= endy; y_dir++)
//    {
//        for(x_dir = img.x_pos; x_dir <= endx; x_dir++)
//        {
//            cnt = (y_dir - img.y_pos) * img.width + x_dir - img.x_pos;
//            screen_buffer[y_dir][x_dir] |= img.image[img_num][cnt];
//        }
//    }
//}// end update_buffer

//void ssd1306_update_str_buffer(uint8_t Ypos, uint8_t Xpos, char str[], uint8_t screen_buffer[][128])
//{
//    uint8_t i, j, cnt_col, cnt_row;
//
//    cnt_col = Xpos;
//    cnt_row = Ypos;
//    i = 0;
//
//    while(str[i])
//    {
//        if(cnt_row > 8) break;
//
//        for(j=0; j < 5; j++)
//        {
//            screen_buffer[cnt_row][cnt_col] = ASCII[str[i]-0x20][j];
//            if((cnt_col+1) > 127)
//            {
//                if((cnt_row+1)>8)
//                {
//                    break;
//                }
//                else
//                {
//                    cnt_row++;
//                    cnt_col = Xpos;
//                }
//            }
//            else
//            {
//                cnt_col++;
//            }
//        }
//        i++;
//    }
//}// end update_str_buffer


void ssd1306_update_buffer_bit(Img_Type img, uint8_t img_num, uint8_t screen_buffer[][128])
{
    int endx, startx, x_dir;
    int endy, starty, y_dir;

    int y_offset, cnt_1,cnt_2;

    int buffer_height = 8;
    int buffer_witdh = 128;
    int start_img_byte =0;
    int start_img_x, start_img_x_temp;
    int bit_y_pos_byte =0;


    // Working on the X dimentions

    // Find endx
    if(img.x_pos > buffer_witdh)
    {
        endx = buffer_witdh;
    }
    else if(img.x_pos < 1)
    {
        endx = 0;
    }
    else
    {
        endx = img.x_pos;
    }

    // Find startx
    startx = img.x_pos - img.width;
    if(startx > buffer_witdh)
    {
        startx = buffer_witdh;
    }
    else if (startx < 0)
    {
        startx = 0;
    }

    // Starting the picture x_location to start from
    start_img_x = img.width - img.x_pos;
    if(start_img_x < 0)
    {
        start_img_x = 0;
    }

    // Working on the Y dimensions
    y_offset = img.y_pos % 8;
    bit_y_pos_byte = img.y_pos / 8;
    if(bit_y_pos_byte > buffer_height)
    {
        bit_y_pos_byte = buffer_height;
    }

    // Find endy
    endy = buffer_height - bit_y_pos_byte + 1;
    if(endy < 0)
    {
        endy = buffer_height;
    }
    else
    {
        endy = bit_y_pos_byte + 1;
    }

    // Find starty
    starty = img.y_pos / 8 - img.height;
    if(starty > buffer_height)
    {
        starty = buffer_height;
    }
    else if(starty < 0)
    {
        starty = 0;
    }

    // Starting the picture y_location to start from
    start_img_byte = img.height - bit_y_pos_byte - 1;
    if(start_img_byte < 0)
    {
        start_img_byte = -1;
    }

    // Running the display
    for(y_dir = starty; y_dir < endy; y_dir++)
    {
        start_img_x_temp = start_img_x;
        for(x_dir = startx; x_dir < endx; x_dir++)
        {
            if(start_img_byte == -1)
            {
                cnt_1 = start_img_x;
            }
            else
            {
                cnt_1 = (start_img_byte)*img.width + start_img_x_temp;
            }
            cnt_2 = (start_img_byte + 1)*img.width + start_img_x_temp;
            start_img_x_temp++;

            //Start building the picture
            if(start_img_byte == -1)
            {
                // beginning of the picture
                screen_buffer[y_dir][x_dir] |= (img.image[img_num][cnt_2] << (y_offset));
            }
            else if (start_img_byte < img.height-1)
            {
                // inside the picture
                screen_buffer[y_dir][x_dir] |= (img.image[img_num][cnt_2] << (y_offset)) | \
                                              (img.image[img_num][cnt_1] >> (8-y_offset));
            }
            else
            {
                screen_buffer[y_dir][x_dir] |= (img.image[img_num][cnt_1] >> (8-y_offset));
            }
        }
        start_img_byte++;
    }

}

/**
 * @brief Displays only 1 digit number.
 */
void ssd1306_update_big_nbr(uint8_t number, uint8_t x_pos, uint8_t y_pos, uint8_t screen_buffer[][128])
{
    x_pos += BIGNUMBERS_WIDTH;

    int endx, startx, x_dir;
    int endy, starty, y_dir;

    int y_offset, cnt_1,cnt_2;

    int buffer_height = 8;
    int buffer_witdh = 128;
    int start_img_byte =0;
    int start_img_x, start_img_x_temp;
    int bit_y_pos_byte =0;

    const uint8_t *image = BigNumbers_Get_Bitmap(number);


    // Working on the X dimentions

    // Find endx
    if(x_pos > buffer_witdh)
    {
        endx = buffer_witdh;
    }
    else if(x_pos < 1)
    {
        endx = 0;
    }
    else
    {
        endx = x_pos;
    }

    // Find startx
    startx = x_pos - BIGNUMBERS_WIDTH;
    if(startx > buffer_witdh)
    {
        startx = buffer_witdh;
    }
    else if (startx < 0)
    {
        startx = 0;
    }

    // Starting the picture x_location to start from
    start_img_x = BIGNUMBERS_WIDTH - x_pos;
    if(start_img_x < 0)
    {
        start_img_x = 0;
    }

    // Working on the Y dimensions
    y_offset = y_pos % 8;
    bit_y_pos_byte = y_pos / 8;
    if(bit_y_pos_byte > buffer_height)
    {
        bit_y_pos_byte = buffer_height;
    }

    // Find endy
    endy = buffer_height - bit_y_pos_byte + 1;
    if(endy < 0)
    {
        endy = buffer_height;
    }
    else
    {
        endy = bit_y_pos_byte + 1;
    }

    // Find starty
    starty = y_pos / 8 - BIGNUMBERS_HEIGHT;
    if(starty > buffer_height)
    {
        starty = buffer_height;
    }
    else if(starty < 0)
    {
        starty = 0;
    }

    // Starting the picture y_location to start from
    start_img_byte = BIGNUMBERS_HEIGHT - bit_y_pos_byte - 1;
    if(start_img_byte < 0)
    {
        start_img_byte = -1;
    }

    // Running the display
    for(y_dir = starty; y_dir < endy; y_dir++)
    {
        start_img_x_temp = start_img_x;
        for(x_dir = startx; x_dir < endx; x_dir++)
        {
            if(start_img_byte == -1)
            {
                cnt_1 = start_img_x;
            }
            else
            {
                cnt_1 = (start_img_byte)*BIGNUMBERS_WIDTH + start_img_x_temp;
            }
            cnt_2 = (start_img_byte + 1)*BIGNUMBERS_WIDTH + start_img_x_temp;
            start_img_x_temp++;

            //Start building the picture
            if(start_img_byte == -1)
            {
                // beginning of the picture
                screen_buffer[y_dir][x_dir] |= (image[cnt_2] << (y_offset));
            }
            else if (start_img_byte < BIGNUMBERS_HEIGHT-1)
            {
                // inside the picture
                screen_buffer[y_dir][x_dir] |= (image[cnt_2] << (y_offset)) | \
                                              (image[cnt_1] >> (8-y_offset));
            }
            else
            {
                screen_buffer[y_dir][x_dir] |= (image[cnt_1] >> (8-y_offset));
            }
        }
        start_img_byte++;
    }

}

/**
 * @brief Displays up to 10 digits number (0 to 4294967295)
 */
void ssd1306_update_big_nbrs(uint16_t number, uint8_t x_pos, uint8_t y_pos, uint8_t screen_buffer[][128])
{
    uint8_t digits[10];
    uint8_t digits_len = 0;

    for(uint8_t i = 0; i < 10; i++)
    {
        if(number < 10)
        {
            digits[i] = number;
            digits_len++;
            break;
        }
        else
        {
            digits[i] = number % 10;
            digits_len++;
            number /= 10;
        }
    }



    for(uint8_t i = 0; i < digits_len; i++)
    {
        ssd1306_update_big_nbr(digits[digits_len - i - 1], x_pos+(i*BIGNUMBERS_WIDTH), y_pos, screen_buffer);
    }
}

void ssd1306_update_str_buffer_bit(short Ypos, short Xpos, int text_space, char str[], unsigned char screen_buffer[][128])
{
    int i,j;
    int x_dir, y_dir,startx, endx,endy,starty,cnt, cnt_1,cnt_3,y_offset;
    int bit_y_pos_byte =0; // get the number of bytes
    int start_img_x, start_img_x_temp;
    int start_img_byte = 0; /// Variable to check from where getting the downlad
    int buffer_height = 8;
    int buffer_width = 127;
    //int text_space =72;
    int str_w,str_h,str_len;

    // Get str dimension
    i=0;
    str_len=0;
    while(str[i])
    {
        str_len++;
        i++;
    }

    str_len *= 5;
    if(text_space == -1)
    {
        text_space = str_len;
    }
    else if(text_space>buffer_width)
    {
        text_space = buffer_width;
    }
    if(str_len>text_space)
    {
        str_w = text_space;
    }
    else
    {
        str_w = str_len;
    }
    str_h = str_len / text_space;
    if(str_len % text_space)
    {
        str_h++;
    }

    // Find endx
    if((Xpos)>buffer_width)
    {
        endx = buffer_width;
    }
    else if((Xpos)<1)
    {
        endx = 0;
    }
    else{
        endx = Xpos;
    }
    //find startx
    startx = Xpos-str_w;
    if(startx > buffer_width)
    {
        startx = buffer_width;
    }
    else if(startx<0)
    {
        startx = 0;
    }
    // Starting x_location from the

    start_img_x = str_w - Xpos;
    if(start_img_x<0)
    {
        start_img_x = 0;
    }


    y_offset = Ypos % 8;

    bit_y_pos_byte = Ypos/8;
    if(Ypos%8)

        endy =  bit_y_pos_byte +1;
    if(endy> buffer_height)
    {
        endy = buffer_height;
    }

    start_img_byte =   str_h - bit_y_pos_byte -1;
    starty = Ypos / 8 - str_h;


    if(starty > buffer_height)
    {
        starty = buffer_height;
    }
    else if (starty < 0)
    {
        starty = 0;

    }
    else
    {
        //starty--;
        start_img_byte = -1;
    }

    i=0;
    for(y_dir = starty; y_dir<endy; y_dir++)
    {
        start_img_x_temp =start_img_x;
        cnt=0;
        for (x_dir= startx;x_dir < endx; x_dir ++)
        {
            if(start_img_byte==-1)
            {
                cnt_1 = start_img_x_temp;
            }
            else
            {
                cnt_1 =(start_img_byte)*str_w +start_img_x_temp;
            }
            cnt_3 =(start_img_byte+1)*str_w +start_img_x_temp;

            //
            if((cnt%5)==0)
            {

                for(j=0;j<5;j++)
                {
                    if((cnt_1+j) > (str_len))
                    {
                        break;
                    }
                    if(start_img_byte<0)
                    {
                        //Draw the beg of the pic
                        screen_buffer[y_dir][x_dir] = (ASCII[str[cnt_1/5]-32][j]<<(y_offset));
                    }
                    else if(start_img_byte<str_h-1)
                    {

                        if(cnt_3 <= str_len)
                        {
                            screen_buffer[y_dir][x_dir] = (ASCII[str[cnt_3/5]-32][j]<<( y_offset)) | (ASCII[str[cnt_1/5]-32][j]>>(8- y_offset)) ;
                        }
                        else
                        {
                            screen_buffer[y_dir][x_dir] = (ASCII[str[cnt_1/5]-32][j]>>(8- y_offset)) ;
                        }
                    }
                    else
                    {
                        //Draw the end of the pic

                        screen_buffer[y_dir][x_dir] = (ASCII[str[cnt_1/5]-32][j]>> (8-y_offset));


                    }
                    start_img_x_temp++;
                    cnt++;
                    x_dir++;
                    if(x_dir >= endx)
                    {
                        break;
                    }
                }

                x_dir--;

                if(cnt_1 > str_len)
                {
                    break;
                }
            }
            else
            {
                start_img_x_temp++;
                cnt++;
            }


        }
        start_img_byte++;
    }
    //}

}


