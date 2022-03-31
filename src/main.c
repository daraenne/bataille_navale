//compilation:
//gcc src/*.c -o bin/Prog -I include -L lib -lwsock32
//fichiers de base du c
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
//#include <unistd.h>

//nos fichiers
#include <SetUp.h>
#include <play.h>
#include <Define.h>
#include <Reseau.h>
//#include "device/matrix_spi.h"
#include "HW/i2c_lcd.h"
#include "com/i2c.h"
#include "HW/mcp23008.h"
bateau_t Bateaux[6];

case_t plateau[8][8];
case_t plateau2[8][8];
case_t plateauEnnemi[8][8];

etat_t etat;
extern unsigned char isServeur;


void initlcd(void);
int main(int argc, char *argv[])
{
    initlcd();
    lcd = NULL;

    lcd = i2c_lcd_create("/dev/i2c-1", 0x21, 0x00);

    i2c_lcd_configure(lcd);
    i2c_lcd_backlite_on(lcd);
    i2c_lcd_clear(lcd);
    i2c_lcd_home(lcd);

    etat = Init;
    isServeur=2;
    set_up_matrix();
    printf("serveur : 1\n");
    printf("client :  0\n");
    while((isServeur!=1)&&(isServeur!=0))
    {
        fflush(stdin);
        scanf("%x", &isServeur);
    }
    InitReseau();
    while(1)
    {

        etatCourant(etat);
        etat = etatSuivant(etat);

    }
    ExitServeur();
    return 0;
}

void initlcd(void)
{
    int i;

    I2c_Lcd * lcd = NULL;

    lcd = i2c_lcd_create("/dev/i2c-1", 0x21, 0x00);

    i2c_lcd_configure(lcd);
    i2c_lcd_backlite_on(lcd);
    i2c_lcd_clear(lcd);
    i2c_lcd_home(lcd);

    for (i=0; i < 5; i++)
    {
        i2c_lcd_clear(lcd);
        i2c_lcd_set_cursor(lcd, i, 0);
        i2c_lcd_printf(lcd, "Hello");
        usleep(300000);
    }
    i2c_lcd_set_cursor(lcd, 4, 1);
    i2c_lcd_printf(lcd, "World !!");
    sleep(5);

    i2c_lcd_backlite_off(lcd);
    i2c_lcd_delete(lcd);
}
