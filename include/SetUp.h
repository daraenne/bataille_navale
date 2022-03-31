#ifndef SETUP_H
#define SETUP_H

//fichiers de base du c
#include <stdlib.h>
#include <time.h>

//nos fichiers
#include <Define.h>

//matrice
#include <FonctionsGPIO.h>

#include "HW/i2c_lcd.h"
#include "com/i2c.h"
#include "HW/mcp23008.h"

void setUp_init_bateau(bateau_t bateaux[]);
void setUp_position (bateau_t *bateau);
void setUp_sens (bateau_t *bateau);
void setUp(bateau_t bateaux[]);
unsigned char setUp_choixBateaux(bateau_t bateaux[]);
void setUp_initRandPos(bateau_t bateaux[]);
int setUp_testPosition(bateau_t bateaux);
void setUp_affiche(bateau_t bateaux[]);
void setUp_affiche_bateau(bateau_t *bateau);

//matrice led
void matrix_eteindre(Matrix_Spi *matrice);
void set_up_matrix(void);

I2c_Lcd * lcd;
Matrix_Spi *matrice = NULL;
GPIO_t get_menu;

#endif //!SETUP_H
