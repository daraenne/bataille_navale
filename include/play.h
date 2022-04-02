#ifndef PLAY_H
#define PLAY_H

//nos fichiers
#include <Define.h>
//sur le raspberypi
    #include "HW/i2c_lcd.h"
    #include "com/i2c.h"
    #include "HW/mcp23008.h"
//

etat_t etatSuivant(etat_t etat);
void etatCourant(etat_t etat);

void verifPresenceBateau(unsigned char X, unsigned char Y);
void afficherPlateau(case_t tab[][8]);

char coupXc;
char coupYc;
#endif //!PLAY_H
