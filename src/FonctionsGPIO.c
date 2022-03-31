#include <FonctionsGPIO.h>
#include <gpio.h>
#include <matrix_spi.h>
#include <sys/time.h>
#include <math.h>

GPIO_t GPIO_GetAppuie(void)
{
    if(gpio_get_val(matrice_keyboard.UP) == 0)
        return Haut;
    else if(gpio_get_val(matrice_keyboard.DOWN) == 0)
        return Bas;
    else if(gpio_get_val(matrice_keyboard.RIGHT) == 0)
        return Droite;
    else if(gpio_get_val(matrice_keyboard.LEFT) == 0)
        return Gauche;
    else if(gpio_get_val(touch) == 1){
        while(gpio_get_val(touch) != 0){}
        return Valide;
    }else if(ultrason() == 0)
        return afficheCoup;
    else if(ultrason() == 1)
        return afficheTouche;
    else
        return Rien;
}

void GPIO_AfficherMatrice(case_t tab[][8])
{
    for(char y=0; y<8; y++)
    {
        for(char x=0; x<8; x++)
        {
            switch(tab[x][y])
            {
            case PLEINE:
                matrix_spi_led_on(matrice, x, y);
                break;
            case VIDE:
                matrix_spi_led_off(matrice, x, y);
                break;
            case EXPLOSE:
                matrix_spi_led_on(matrice, x, y);
                break;
            }
        }
    }
    matrix_spi_show(matrice);
}

void matrix_keyboard_init(void)
{
    matrice_keyboard.UP= gpio_create(26,DIR_IN); //colonne 1
    matrice_keyboard.DOWN = gpio_create(13,DIR_IN); //colonne 2
    matrice_keyboard.RIGHT = gpio_create(19,DIR_IN); //colonne 3
    matrice_keyboard.LEFT = gpio_create(25,DIR_IN); //colonne 4
    touch = gpio_create(17, DIR_IN);
}

unsigned char ultrason(void){
    float distance = 0;
    struct timeval debut,fin,delta;
    Gpio* TRIG = gpio_create(16, DIR_OUT);
    Gpio * ECHO = gpio_create(12, DIR_IN);
    gpio_set_val(TRIG,VAL_HIGH);
    usleep(100);
    gpio_set_val(TRIG,VAL_LOW);

    while(gpio_get_val(ECHO) == VAL_LOW)
    {
        gettimeofday(&debut, NULL);
    }
    while(gpio_get_val(ECHO) == VAL_HIGH)
    {
        gettimeofday(&fin, NULL);
    }

    timersub(&fin, &debut, &delta);
    distance = ((delta.tv_usec)/2) * (0.0343);
    //printf("distance:%f\n", distance);
    if(distance < 10) return 0;
    else if (distance < 20) return 1;
    else return 2;
}
