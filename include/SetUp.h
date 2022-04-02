#ifndef SETUP_H
#define SETUP_H

//natif au c
    #include <stdlib.h>
    #include <time.h>
//nos fichiers
    #include <Define.h>
    #include <FonctionsGPIO.h>
//sur la raspberypi
    #include "HW/i2c_lcd.h"
    #include "com/i2c.h"
    #include "HW/mcp23008.h"
//

void setUp_sens (bateau_t *bateau);
void setUp(bateau_t bateaux[]);
unsigned char setUp_choixBateaux(bateau_t bateaux[]);
void setUp_position(bateau_t bateaux[]);
void setUp_affiche(bateau_t bateaux[]);
void setUp_affiche_bateau(bateau_t *bateau);

//matrice led
void matrix_eteindre(Matrix_Spi *matrice);
void set_up_matrix(void);

I2c_Lcd * lcd;
Matrix_Spi *matrice;
GPIO_t get_menu;

#endif //!SETUP_H
