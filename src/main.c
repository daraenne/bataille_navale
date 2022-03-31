//compilation:
//gcc src/*.c -o bin/Prog -I include -L lib -lCodes
//fichiers de base du c
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

//nos fichiers
#include <SetUp.h>
#include <play.h>
#include <Define.h>
#include <Reseau.h>
//sur la raspberypi
#include "HW/i2c_lcd.h"
#include "com/i2c.h"
#include "HW/mcp23008.h"

etat_t etat;
extern unsigned char isServeur;

void initlcd(void);

int main(int argc, char *argv[]) {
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
    while((isServeur!=1)&&(isServeur!=0)) {
        fflush(stdin);
        scanf("%x", &isServeur);
    }
    InitReseau();
    while(1) {
        etatCourant(etat);
        etat = etatSuivant(etat);
    }
    //normalement jamais atteint
    ExitServeur();
    return 0;
}

void initlcd(void) {
    //fonction servant simplement a creer puis a fermer un i2c_lcd pour forcer la RAZ du LCD
    int i;

    I2c_Lcd * lcd = NULL;

    lcd = i2c_lcd_create("/dev/i2c-1", 0x21, 0x00);

    i2c_lcd_configure(lcd);
    i2c_lcd_backlite_on(lcd);
    i2c_lcd_clear(lcd);
    i2c_lcd_home(lcd);

    for (i=0; i < 5; i++) {
        i2c_lcd_clear(lcd);
        i2c_lcd_set_cursor(lcd, i, 0);
        i2c_lcd_printf(lcd, "Hello");
        sleep(1);
    }
    i2c_lcd_set_cursor(lcd, 4, 1);
    i2c_lcd_printf(lcd, "World !!");
    sleep(3);

    i2c_lcd_backlite_off(lcd);
    i2c_lcd_delete(lcd);
}
