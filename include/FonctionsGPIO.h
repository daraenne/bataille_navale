#ifndef GPIO_H
#define GPIO_H
//nos fichiers
    #include <Define.h>
    #include <gpio.h>
//natif au c
    #include <matrix_spi.h>
//

typedef enum {Haut,Bas,Gauche,Droite,Valide,Rien, afficheCoup, afficheTouche} GPIO_t;

GPIO_t GPIO_GetAppuie(void);
void GPIO_AfficherMatrice(case_t tab[][8]);
unsigned char ultrason(void);
void matrix_keyboard_init(void);

typedef struct {
    Gpio * UP;
    Gpio * DOWN;
    Gpio * RIGHT;
    Gpio * LEFT;
} MatrixKeyboard_t;

MatrixKeyboard_t matrice_keyboard;
Matrix_Spi *matrice;
Matrix_Spi *matricecoup;
Gpio * touch;

#endif //!GPIO_H
