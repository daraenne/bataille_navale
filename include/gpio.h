/*
 * gpio.h
 *
 *  Created on: 9 juin 2019
 *      Author: florian
 */

#ifndef INC_GPIO_H_
#define INC_GPIO_H_

#include "board/raspberry/gpio_dev.h"

/* C++ */
#ifdef __cplusplus
extern "C" {
#endif

enum BOARD {
	Board_Unknow,
	Board_Pi3,
	Board_BBBlue,
	Board_BBBlack,
	Board_Max,
};
typedef enum BOARD Board;

enum VAL {
	VAL_LOW,
	VAL_HIGH,
};
typedef enum VAL Val;

enum DIR {
	DIR_IN,
	DIR_OUT,
};
typedef enum DIR Dir;

enum PULL_UD {
	PULL_DOWN,
	PULL_UP,
};
typedef enum PULL_UD Pull_UD;

struct GPIO {

	/* Device */
	Gpio_dev * gpio_dev;

	/* Data */
	int num_gpio;
	int num_pin;

	Dir dir;
	Pull_UD pullud;

	/* Ctrl Gpio */
	int ctrl_idx;
	uint32_t mask;

	/* Function Sel */
	int fct_idx;
	int fct_offset;
	uint32_t funct;
	uint32_t funct_old;

};
typedef struct GPIO Gpio;

Gpio * gpio_create(int num_gpio, Dir dir);
//Gpio * gpio_create_from_pin(int num_pin); /* In the time : Only RPI */
void   gpio_delete(Gpio * gpio);

void gpio_init(Gpio * gpio, int num_gpio, Dir dir);
//void gpio_init_form_pin(Gpio * gpio, int num_pin); /* In the time : Only RPI */
void gpio_exit(Gpio * gpio);

int  gpio_get_val(Gpio * gpio);
Dir  gpio_get_dir(Gpio * gpio);
int  gpio_get_sel(Gpio * gpio);

void gpio_set_val(Gpio * gpio, int val);
void gpio_set_dir(Gpio * gpio, Dir dir);
void gpio_set_pud(Gpio * gpio, Pull_UD pud);

/* C++ */
#ifdef __cplusplus
}
#endif

#endif /* INC_GPIO_H_ */
