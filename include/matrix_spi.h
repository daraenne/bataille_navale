/*
 * MatrixLed_spi.h
 *
 *  Created on: 2 juin 2019
 *      Author: florian
 */

#ifndef INC_MATRIX_SPI_H_
#define INC_MATRIX_SPI_H_

#include "HW/max7219.h"

/* C++ */
#ifdef __cplusplus
extern "C" {
#endif

#define MATRIX_BUFFER 8

struct _MATRIX_SPI {
	/* Spi port and device */
	int port;
	int device;

	/*Device Max7219 On Spi Bus */
	Max7219 * max;

	uint8_t buffer[MATRIX_BUFFER];

};
typedef struct _MATRIX_SPI Matrix_Spi;

Matrix_Spi * matrix_spi_create(int port, int device);
void         matrix_spi_delete(Matrix_Spi * matrix);

void matrix_spi_init(Matrix_Spi * matrix, int port, int device);
void matrix_spi_exit(Matrix_Spi * matrix);

/* Setters */
void matrix_spi_led_on (Matrix_Spi * matrix, int x, int y);
void matrix_spi_led_off(Matrix_Spi * matrix, int x, int y);

void matrix_spi_set_intensity(Matrix_Spi * matrix, int val);

/* Getters */
int matrix_spi_get_led(Matrix_Spi * matrix, int x, int y);

/* Show (Send buffer to Max7219) */
void matrix_spi_show(Matrix_Spi * matrix);

/* Print String into thread */
void matrix_spi_print(Matrix_Spi * matrix, char * str, int tempo_us);
void matrix_spi_threaded_print(Matrix_Spi * matrix, char * str, int tempo_us);

/* C++ */
#ifdef __cplusplus
}
#endif

#endif /* INC_DEVICE_MATRIX_SPI_H_ */
