/*
 * gpio_pi.h
 *
 *  Created on: 22 juil. 2019
 *      Author: florian
 */

#ifndef INC_BOARD_RASPBERRY_GPIO_PI_H_
#define INC_BOARD_RASPBERRY_GPIO_PI_H_

#include "board/raspberry/gpio.h"

/* C++ */
#ifdef __cplusplus
extern "C" {
#endif

/* Pin to Gpio */
struct DATA_PIN {
	Board board;
	int pin;
	int gpio;
};
typedef struct DATA_PIN Data_Pin;

int pin2gpio(Board board, int pin);
int gpio2pin(Board board, int gpio);

/* C++ */
#ifdef __cplusplus
}
#endif

#endif /* INC_BOARD_RASPBERRY_GPIO_PI_H_ */
