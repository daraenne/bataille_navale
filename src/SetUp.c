//natif aun c
    #include <stdio.h>
//nos fichiers
    #include <SetUp.h>
    #include <Define.h>
//

extern case_t plateau[8][8];
extern case_t plateau2[8][8];
extern case_t plateauEnnemi[8][8];
extern case_t plateauCoup[8][8];

void setUp(bateau_t bateaux[]) {
    bateaux[0].nom = "bateau1";
    bateaux[0].lenght = 2;
    bateaux[1].nom = "bateau2";
    bateaux[1].lenght = 2;
    bateaux[2].nom = "bateau3";
    bateaux[2].lenght = 3;
    bateaux[3].nom = "bateau4";
    bateaux[3].lenght = 3;
    bateaux[4].nom = "bateau5";
    bateaux[4].lenght = 4;
    bateaux[5].nom = "bateau6";
    bateaux[5].lenght = 4;
    for (char i = 0; i < 8; i++) {
        for (char j = 0; j < 8; j++) {
            plateau[i][j] = VIDE;
            plateau2[i][j] = VIDE;
            plateauEnnemi[i][j] = VIDE;
            plateauCoup[i][j] = VIDE;
        }
    }
    setUp_position(bateaux);
}

void setUp_position(bateau_t bateaux[]) {
    unsigned char choix = 0, while_bool = 1;
    i2c_lcd_clear(lcd);
    i2c_lcd_set_cursor(lcd, 0, 0);
    i2c_lcd_printf(lcd, "choix config");
    i2c_lcd_set_cursor(lcd, 0, 1);
    i2c_lcd_printf(lcd, "haut bas");
    while (while_bool) {
        switch (GPIO_GetAppuie()) {
        case Haut:
            if (choix == 9) choix = 0;
            else choix++;
            break;
        case Bas:
            if (choix == 0) choix = 9;
            else choix--;
            break;
        case Valide:
            for (char b = 0; b < 6; b++) {
                if (bateaux[b].orientation == GAUCHE) {
                    for (int i = 0; i < bateaux[b].lenght; i++) {
                        plateau[bateaux[b].X+i][bateaux[b].Y] = PLEINE;
                    }
                }
                else if (bateaux[b].orientation == DROITE) {
                    for (int i = 0; i < bateaux[b].lenght; i++) {
                        plateau[bateaux[b].X-i][bateaux[b].Y] = PLEINE;
                    }
                }
                else if (bateaux[b].orientation == HAUT) {
                    for (int i = 0; i < bateaux[b].lenght; i++) {
                        plateau[bateaux[b].X][bateaux[b].Y-i] = PLEINE;
                    }
                }
                else if (bateaux[b].orientation == BAS) {
                    for (int i = 0; i < bateaux[b].lenght; i++) {
                        plateau[bateaux[b].X][bateaux[b].Y+i] = PLEINE;
                    }
                }
                
            }
            while_bool = 0;
            break;
        }
        switch (choix) {
        case 0:
            bateaux[0].X = 0;
            bateaux[0].Y = 7;
            bateaux[0].orientation = GAUCHE; 
            bateaux[1].X = 3;
            bateaux[1].Y = 4;
            bateaux[1].orientation = GAUCHE; 
            bateaux[2].X = 2;
            bateaux[2].Y = 0;
            bateaux[2].orientation = GAUCHE; 
            bateaux[3].X = 1;
            bateaux[3].Y = 1;
            bateaux[3].orientation = BAS; 
            bateaux[4].X = 7;
            bateaux[4].Y = 7;
            bateaux[4].orientation = DROITE; 
            bateaux[5].X = 6;
            bateaux[5].Y = 1;
            bateaux[5].orientation = BAS; 
            setUp_affiche(bateaux);
            break;
        case 1:
            bateaux[0].X = 6;
            bateaux[0].Y = 6;
            bateaux[0].orientation = GAUCHE; 
            bateaux[1].X = 7;
            bateaux[1].Y = 4;
            bateaux[1].orientation = DROITE; 
            bateaux[2].X = 3;
            bateaux[2].Y = 1;
            bateaux[2].orientation = BAS; 
            bateaux[3].X = 0;
            bateaux[3].Y = 1;
            bateaux[3].orientation = GAUCHE; 
            bateaux[4].X = 7;
            bateaux[4].Y = 0;
            bateaux[4].orientation = BAS; 
            bateaux[5].X = 0;
            bateaux[5].Y = 4;
            bateaux[5].orientation = BAS; 
            setUp_affiche(bateaux);
            break;
        case 2:
            bateaux[0].X = 1;
            bateaux[0].Y = 0;
            bateaux[0].orientation = BAS; 
            bateaux[1].X = 6;
            bateaux[1].Y = 1;
            bateaux[1].orientation = BAS; 
            bateaux[2].X = 1;
            bateaux[2].Y = 7;
            bateaux[2].orientation = GAUCHE; 
            bateaux[3].X = 3;
            bateaux[3].Y = 4;
            bateaux[3].orientation = DROITE; 
            bateaux[4].X = 4;
            bateaux[4].Y = 0;
            bateaux[4].orientation = BAS; 
            bateaux[5].X = 1;
            bateaux[5].Y = 4;
            bateaux[5].orientation = GAUCHE; 
            setUp_affiche(bateaux);
            break;
        case 3:
            bateaux[0].X = 1;
            bateaux[0].Y = 1;
            bateaux[0].orientation = BAS; 
            bateaux[1].X = 0;
            bateaux[1].Y = 4;
            bateaux[1].orientation = GAUCHE; 
            bateaux[2].X = 7;
            bateaux[2].Y = 0;
            bateaux[2].orientation = DROITE; 
            bateaux[3].X = 4;
            bateaux[3].Y = 1;
            bateaux[3].orientation = BAS; 
            bateaux[4].X = 6;
            bateaux[4].Y = 6;
            bateaux[4].orientation = DROITE; 
            bateaux[5].X = 4;
            bateaux[5].Y = 7;
            bateaux[5].orientation = DROITE; 
            setUp_affiche(bateaux);
            break;
        case 4:
            bateaux[0].X = 4;
            bateaux[0].Y = 6;
            bateaux[0].orientation = HAUT; 
            bateaux[1].X = 5;
            bateaux[1].Y = 7;
            bateaux[1].orientation = DROITE; 
            bateaux[2].X = 3;
            bateaux[2].Y = 0;
            bateaux[2].orientation = GAUCHE; 
            bateaux[3].X = 3;
            bateaux[3].Y = 2;
            bateaux[3].orientation = GAUCHE; 
            bateaux[4].X = 0;
            bateaux[4].Y = 0;
            bateaux[4].orientation = BAS; 
            bateaux[5].X = 7;
            bateaux[5].Y = 7;
            bateaux[5].orientation = HAUT; 
            setUp_affiche(bateaux);
            break;
        case 5:
            bateaux[0].X = 7;
            bateaux[0].Y = 1;
            bateaux[0].orientation = BAS; 
            bateaux[1].X = 3;
            bateaux[1].Y = 7;
            bateaux[1].orientation = HAUT; 
            bateaux[2].X = 0;
            bateaux[2].Y = 2;
            bateaux[2].orientation = GAUCHE; 
            bateaux[3].X = 0;
            bateaux[3].Y = 5;
            bateaux[3].orientation = GAUCHE; 
            bateaux[4].X = 0;
            bateaux[4].Y = 0;
            bateaux[4].orientation = GAUCHE; 
            bateaux[5].X = 5;
            bateaux[5].Y = 2;
            bateaux[5].orientation = BAS; 
            setUp_affiche(bateaux);
            break;
        case 6:
            bateaux[0].X = 0;
            bateaux[0].Y = 0;
            bateaux[0].orientation = BAS; 
            bateaux[1].X = 2;
            bateaux[1].Y = 0;
            bateaux[1].orientation = DROITE; 
            bateaux[2].X = 1;
            bateaux[2].Y = 5;
            bateaux[2].orientation = BAS; 
            bateaux[3].X = 7;
            bateaux[3].Y = 6;
            bateaux[3].orientation = DROITE; 
            bateaux[4].X = 7;
            bateaux[4].Y = 1;
            bateaux[4].orientation = DROITE; 
            bateaux[5].X = 4;
            bateaux[5].Y = 2;
            bateaux[5].orientation = BAS; 
            setUp_affiche(bateaux);
            break;
        case 7:
            bateaux[0].X = 1;
            bateaux[0].Y = 7;
            bateaux[0].orientation = GAUCHE; 
            bateaux[1].X = 6;
            bateaux[1].Y = 7;
            bateaux[1].orientation = DROITE; 
            bateaux[2].X = 6;
            bateaux[2].Y = 0;
            bateaux[2].orientation = BAS; 
            bateaux[3].X = 6;
            bateaux[3].Y = 4;
            bateaux[3].orientation = BAS; 
            bateaux[4].X = 1;
            bateaux[4].Y = 1;
            bateaux[4].orientation = GAUCHE; 
            bateaux[5].X = 4;
            bateaux[5].Y = 3;
            bateaux[5].orientation = BAS; 
            setUp_affiche(bateaux);
            break;
        case 8:
            bateaux[0].X = 1;
            bateaux[0].Y = 1;
            bateaux[0].orientation = BAS; 
            bateaux[1].X = 0;
            bateaux[1].Y = 5;
            bateaux[1].orientation = BAS; 
            bateaux[2].X = 7;
            bateaux[2].Y = 2;
            bateaux[2].orientation = DROITE; 
            bateaux[3].X = 1;
            bateaux[3].Y = 6;
            bateaux[3].orientation = GAUCHE; 
            bateaux[4].X = 4;
            bateaux[4].Y = 1;
            bateaux[4].orientation = BAS; 
            bateaux[5].X = 7;
            bateaux[5].Y = 7;
            bateaux[5].orientation = DROITE; 
            setUp_affiche(bateaux);
            break;
        case 9:
            bateaux[0].X = 7;
            bateaux[0].Y = 2;
            bateaux[0].orientation = BAS; 
            bateaux[1].X = 5;
            bateaux[1].Y = 1;
            bateaux[1].orientation = DROITE; 
            bateaux[2].X = 3;
            bateaux[2].Y = 4;
            bateaux[2].orientation = BAS; 
            bateaux[3].X = 1;
            bateaux[3].Y = 7;
            bateaux[3].orientation = GAUCHE; 
            bateaux[4].X = 1;
            bateaux[4].Y = 0;
            bateaux[4].orientation = BAS; 
            bateaux[5].X = 5;
            bateaux[5].Y = 6;
            bateaux[5].orientation = HAUT; 
            setUp_affiche(bateaux);
            break;
        }
    }
}

void set_up_matrix(void) {
    matrice = matrix_spi_create(0, 1);
    matrix_eteindre(matrice);
    matrix_spi_led_on(matrice, 7, 0);
    matrix_spi_show(matrice);
    matrix_keyboard_init();
}

void matrix_eteindre(Matrix_Spi *matrice) {
    for (int y = 0; y < 8; y++) {
        for (int i = 0; i < 8; i++) {
            matrix_spi_led_off(matrice, i, y);
        }
    }
}

void setUp_affiche(bateau_t bateaux[]) {
    printf("+------------------+\n");
    for (unsigned char i = 0; i < 6; i++) {
        printf("| nom = %10s |\n", bateaux[i].nom);
        printf("| pos X = %8d |\n", bateaux[i].X);
        printf("| pos Y = %8d |\n", bateaux[i].Y);
        printf("| orientation = %2d |\n", bateaux[i].orientation);
        printf("| taille = %7d |\n", bateaux[i].lenght);
        printf("+------------------+\n");
    }
    setUp_affiche_bateau(&bateaux[0]);
    setUp_affiche_bateau(&bateaux[1]);
    setUp_affiche_bateau(&bateaux[2]);
    setUp_affiche_bateau(&bateaux[3]);
    setUp_affiche_bateau(&bateaux[4]);
    setUp_affiche_bateau(&bateaux[5]);
}

void setUp_affiche_bateau(bateau_t *bateau) {
    switch (bateau->orientation) {
    case HAUT:
        for (int i = 0; i < bateau->lenght; i++) matrix_spi_led_on(matrice, bateau->X, bateau->Y - i);
        break;
    case BAS:
        for (int i = 0; i < bateau->lenght; i++) matrix_spi_led_on(matrice, bateau->X, bateau->Y + i);
        break;
    case GAUCHE:
        for (int i = 0; i < bateau->lenght; i++) matrix_spi_led_on(matrice, bateau->X + i, bateau->Y);
        break;
    case DROITE:
        for (int i = 0; i < bateau->lenght; i++) matrix_spi_led_on(matrice, bateau->X - i, bateau->Y);
        break;
    }
    matrix_spi_show(matrice);
}
