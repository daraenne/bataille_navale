//natif au C
    #include <stdio.h>
//nos fichiers
    #include <Define.h>
    #include <Reseau.h>
    #include <play.h>
    #include <SetUp.h>
    #include <gpio.h>
//

bateau_t Bateaux[6];

case_t plateau[8][8];
case_t plateau2[8][8];
case_t plateauCoup[8][8];
case_t plateauEnnemi[8][8];

unsigned char finDeJeux;
unsigned char coupX[2];
unsigned char coupY[2];

void verifPresenceBateau(unsigned char X, unsigned char Y) {
    switch(plateau[X][Y]) {
    case PLEINE:
        envoieResultat(PLEINE);
        printf("plein\n");
        break;
    case VIDE:
        envoieResultat(VIDE);
        printf("vide\n");
        break;
    case EXPLOSE:
        envoieResultat(EXPLOSE);
        printf("explose\n");
        break;
    }
}

void etatCourant(etat_t etat) {
    case_t Res;
    transmission_t recept;
    unsigned char while_bool = 1, defaite = 1;
    switch(etat) {
    case Init:
        printf("Joueur 1 \n");
        setUp(Bateaux);
        setUp_affiche(Bateaux);
        break;
    case Tour:
        //choix du X du coup
        printf("choix X:\n");
        do {
            switch(GPIO_GetAppuie()) {
            case Haut:
                if(coupY[0]==0) coupY[0]=7;
                else coupY[0]--;

                printf("UP\n position.x=%d, position.y=%d\n", coupX[0], coupY[0]);
                i2c_lcd_clear(lcd);
                coupXc = coupX[0]+'0';
                coupYc = coupY[0]+'0';
                i2c_lcd_set_cursor(lcd,0, 0);
                i2c_lcd_printf(lcd, "X: ");
                i2c_lcd_printf(lcd,&coupXc);
                i2c_lcd_set_cursor(lcd,0, 1);
                i2c_lcd_printf(lcd, "Y: ");
                i2c_lcd_printf(lcd,&coupYc);
                matrix_eteindre(matrice);
                matrix_spi_led_on(matrice, coupX[0], coupY[0]);
                matrix_spi_show(matrice);
                break;
            case Bas :
                if(coupY[0]==7) coupY[0]=0;
                else coupY[0]++;

                printf("DOWN\n position.x=%d, position.y=%d\n", coupX[0], coupY[0]);
                i2c_lcd_clear(lcd);
                coupXc = coupX[0]+'0';
                coupYc = coupY[0]+'0';
                i2c_lcd_set_cursor(lcd,0, 0);
                i2c_lcd_printf(lcd, "X: ");
                i2c_lcd_printf(lcd,&coupXc);
                i2c_lcd_set_cursor(lcd,0, 1);
                i2c_lcd_printf(lcd, "Y: ");
                i2c_lcd_printf(lcd,&coupYc);
                matrix_eteindre(matrice);
                matrix_spi_led_on(matrice, coupX[0], coupY[0]);
                matrix_spi_show(matrice);
                break;
            case Gauche :
                if(coupX[0]==7) coupX[0]=0;
                else coupX[0]++;

                printf("LEFT\n position.x=%d, position.y=%d\n", coupX[0], coupY[0]);
                i2c_lcd_clear(lcd);
                coupXc = coupX[0]+'0';
                coupYc = coupY[0]+'0';
                i2c_lcd_set_cursor(lcd,0, 0);
                i2c_lcd_printf(lcd, "X: ");
                i2c_lcd_printf(lcd,&coupXc);
                i2c_lcd_set_cursor(lcd,0, 1);
                i2c_lcd_printf(lcd, "Y: ");
                i2c_lcd_printf(lcd,&coupYc);
                matrix_eteindre(matrice);
                matrix_spi_led_on(matrice, coupX[0], coupY[0]);
                matrix_spi_show(matrice);
                break;
            case Droite :
                if(coupX[0]==0) coupX[0]=7;
                else coupX[0]--;

                printf("RIGHT\n position.x=%d, position.y=%d\n", coupX[0], coupY[0]);
                i2c_lcd_clear(lcd);
                coupXc = coupX[0]+'0';
                coupYc = coupY[0]+'0';
                i2c_lcd_set_cursor(lcd,0, 0);
                i2c_lcd_printf(lcd, "X: ");
                i2c_lcd_printf(lcd,&coupXc);
                i2c_lcd_set_cursor(lcd,0, 1);
                i2c_lcd_printf(lcd, "Y: ");
                i2c_lcd_printf(lcd,&coupYc);
                matrix_eteindre(matrice);
                matrix_spi_led_on(matrice, coupX[0], coupY[0]);
                matrix_spi_show(matrice);
                break;
            case Valide :
                while_bool = 0;
                break;
            case afficheCoup:
                printf("affichecoup\n");
                for(char y=0; y<8; y++) {
                    for(char x=0; x<8; x++) {
                        switch(plateauCoup[x][y]) {
                        case VIDE:
                            matrix_spi_led_off(matrice, x, y);
                            break;
                        case EXPLOSE:
                            matrix_spi_led_on(matrice, x, y);
                            break;
                        case PLEINE:
                            matrix_spi_led_on(matrice, x, y);
                            break;
                        }
                    }
                }
                matrix_spi_show(matrice);
                break;
            case afficheTouche:
                printf("afficheTouche\n");
                for(char y=0; y<8; y++) {
                    for(char x=0; x<8; x++) {
                        switch(plateau2[x][y]) {
                        case VIDE:
                            matrix_spi_led_off(matrice, x, y);
                            break;
                        case EXPLOSE:
                            matrix_spi_led_on(matrice, x, y);
                            break;
                        case PLEINE:
                            matrix_spi_led_on(matrice, x, y);
                            break;
                        }
                    }
                }
                matrix_spi_show(matrice);
                break;
            }
            usleep(100000);
        }
        while (while_bool);
        while_bool = 1;
        //envoie du coup
        printf("fin choix coup\n");
        plateauCoup[coupX[0]][coupY[0]] = PLEINE;
        envoieCoup(coupX[0],coupY[0]);
        //reception du coup ennemy
        recept = receptionCoup();
        coupX[1] = recept.X;
        coupY[1] = recept.Y;
        plateauEnnemi[coupX[1]][coupY[1]] = EXPLOSE;
        break;
    case Verif:
        printf("X de l'autre joueur :%d\n",coupX[1]);
        printf("Y de l'autre joueur :%d\n",coupY[1]);
        verifPresenceBateau(coupX[1],coupY[1]);

        Res = receptionResultat();
        switch(Res) {
        case PLEINE:
            plateau2[coupX[0]][coupY[0]] = PLEINE;
            break;
        case VIDE:
            plateau2[coupX[0]][coupY[0]] = VIDE;
            break;
        case EXPLOSE:
            plateau2[coupX[0]][coupY[0]] = EXPLOSE;
            break;
        }
        break;
    case  FinTour:
        finDeJeux = 1;
        defaite = 1;
        for(char i=0; i<8; i++) {
            for(char j=0; j<8; j++) {
                if ((plateauEnnemi[i][j] == VIDE) && (plateau[i][j] == PLEINE)){
                    finDeJeux = 0;
                    defaite = 0;
                }
            }
        }
        if (finDeJeux) envoieFinDePartie(1);
        else envoieFinDePartie(0)
        if(receptionFinDePartie()){
            finDeJeux = 1;
            defaite = 0;
        }
        break;
    case Fin:
        if(defaite){
            i2c_lcd_clear(lcd);
            i2c_lcd_set_cursor(lcd,0, 0);
            i2c_lcd_printf(lcd, "vous avez perdu");
        }else{
            i2c_lcd_clear(lcd);
            i2c_lcd_set_cursor(lcd,0, 0);
            i2c_lcd_printf(lcd, "vous avez gagné");
        }
        ExitServeur();
        exit(0);
        break;
    }
}

etat_t etatSuivant(etat_t etat)
{
    switch(etat) {
    case Init:
        etat = Tour;
        break;
    case Tour:
        etat = Verif;
        break;
    case Verif:
        etat = FinTour;
        break;
    case  FinTour:
        if(finDeJeux)
            etat = Fin;
        else
            etat = Tour;
        break;
    }
    return etat;
}
