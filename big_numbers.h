#ifndef DRIVERS_SSD_1306_DRIVER_BIG_NUMBERS_H_
#define DRIVERS_SSD_1306_DRIVER_BIG_NUMBERS_H_

#include <stdint.h>

#define BIGNUMBERS_HEIGHT 3
#define BIGNUMBERS_WIDTH 18

const uint8_t * BigNumbers_Get_Bitmap(uint8_t number);

#endif /* DRIVERS_SSD_1306_DRIVER_BIG_NUMBERS_H_ */
