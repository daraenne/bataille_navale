//fichiers de base du c
#include <stdio.h>
//nos fichiers
#include <SetUp.h>
#include <Define.h>


Matrix_Spi *matrice = NULL;

extern case_t plateau[8][8];
extern case_t plateau2[8][8];
extern case_t plateauEnnemi[8][8];

void setUp_init_bateau(bateau_t bateaux[])
{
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
    bateaux[5].nom = "porteAvion";
    bateaux[5].lenght = 3;
    for(char i=0; i<8; i++)
    {
        for(char j=0; j<8; j++)
        {
            plateau[i][j] = VIDE;
            plateau2[i][j] = VIDE;
            plateauEnnemi[i][j] = VIDE;
        }
    }
    setUp_initRandPos(bateaux);
}

void setUp_position(bateau_t *bateau)
{
    unsigned char while_bool = 1, get_pos;
    printf("choix position (tapez entrez pour sortir):\n");
    while(while_bool)
    {
        printf("position X :%d || position Y :%d   \r", bateau->X, bateau->Y);
        fflush(stdin);
        scanf("%c", &get_pos);
        switch (get_pos)
        {
        case t_entree:
            while_bool = 0;
            break;
        case t_haut:
            bateau->Y++;
            if (bateau->Y > 8)
            {
                bateau->Y = 0;
            }
            break;
        case t_bas:
            if (bateau->Y == 0)
            {
                bateau->Y = 9;
            }
            bateau->Y--;
            break;
        case t_gauche:
            if((bateau->X) == 0)
            {
                bateau->X=9;
            }
            bateau->X--;
            break;
        case t_droite:
            bateau->X ++;
            if(bateau->X > 8)
            {
                bateau->X=0;
            }
            break;
        }
    }
    while_bool = 1;
    printf("position X :%d || position Y :%d\n", bateau->X, bateau->Y);
}

void setUp_sens(bateau_t *bateau)
{
    unsigned char while_bool = 1;
    unsigned char get_sens;
    printf("choix sens (tapez entrez pour sortir):\n");
    while(while_bool)
    {
        printf("orientation = %d\r",bateau->orientation);
        fflush(stdin);
        scanf("%c", &get_sens);
        switch (get_sens)
        {
        case t_entree:
            while_bool = 0;
            break;
        case t_espace:
            bateau->orientation++;
            if (bateau->orientation == 4)
            {
                bateau->orientation = 0;
            }
        }
    }
    while_bool = 1;
    printf("orientation = %d\n", bateau->orientation);
}

unsigned char setUp_choixBateaux(bateau_t bateaux[])
{
    unsigned char while_bool = 1, get_bateau, index_bateau = 0;
    printf("quelle bateau voulez vous :\n");
    printf("%s              \r", bateaux[index_bateau].nom);
    while(while_bool)
    {
        fflush(stdin);
        scanf("%c", &get_bateau);
        switch (get_bateau)
        {
        case t_entree:
            while_bool = 0;
            break;
        case t_droite:
            index_bateau ++;
            if(index_bateau == 6)
            {
                index_bateau = 0;
            }
            break;
        case t_gauche:
            index_bateau --;
            if(index_bateau == 255)
            {
                index_bateau = 5;
            }
            break;
        }
        printf("%s              \r",bateaux[index_bateau].nom);
    }
    while_bool = 1;
    printf("%s              \n",bateaux[index_bateau].nom);

    return index_bateau;
}

void setUp(bateau_t bateaux[])
{
    unsigned char while_bool = 1, while_menu = 1, index_bateau;
    typedef enum
    {
        menu,
        random,
        fin_setUp
    } etat_t;
    etat_t etat = menu;
    setUp_init_bateau(bateaux);
    while (while_bool)
    {
        switch (etat)
        {
        case menu:
            printf("HAUT: CHOIX \t BAS: QUITTER \r");
            i2c_lcd_set_cursor(lcd,0, 0);
            i2c_lcd_printf(lcd, "HAUT: CHOIX");
            i2c_lcd_set_cursor(lcd,0, 1);
            i2c_lcd_printf(lcd, "BAS: QUITTER");
            get_menu = GPIO_GetAppuie();
            if(get_menu==Haut)
            {
                etat=random;
            }
            if(get_menu==Valide)
            {
                etat=fin_setUp;
            }
            break;
        case random:
            get_menu = GPIO_GetAppuie();
            if(get_menu==Haut)
            {
                i2c_lcd_set_cursor(lcd,0, 0);
                i2c_lcd_printf(lcd, "HAUT: nouveau");
                i2c_lcd_set_cursor(lcd,0, 1);
                i2c_lcd_printf(lcd, "BAS: confimer");
                matrix_eteindre(matrice);
                for(char i=0; i<8; i++)
                {
                    for(char j=0; j<8; j++)
                    {
                        plateau[i][j] = VIDE;
                    }
                }
                setUp_initRandPos(bateaux);
                setUp_affiche(bateaux);
                setUp_affiche_bateau(bateaux);
            }
            if(get_menu == Valide)
            {
                etat=fin_setUp;
            }
            break;

        case fin_setUp:
            while_bool = 0;
            break;
        }
    }
    while_bool = 1;
}

void setUp_initRandPos(bateau_t bateaux[])
{
    unsigned char memoryX, memoryY,memoryRand;
    srand(time(NULL));
    for(char i=0; i<NB_BATEAU; i++)
    {
        do
        {
            // orientation
            bateaux[i].orientation = rand() % 4;

            //posX et Y
            bateaux[i].X = rand() % 8;
            bateaux[i].Y = rand() % 8;
        }
        while(setUp_testPosition(bateaux[i]));
        //plateau

        for(char j=0; j<bateaux[i].lenght; j++)
        {
            switch(bateaux[i].orientation)
            {
            case BAS:
                if ((bateaux[i].Y + j) >= 0)
                    plateau[bateaux[i].X][bateaux[i].Y + j] = PLEINE;
                break;
            case DROITE:
                if ((bateaux[i].X - j) <= 7)
                    plateau[bateaux[i].X -j][bateaux[i].Y] = PLEINE;
                break;
            case HAUT:
                if ((bateaux[i].Y - j) <= 7)
                    plateau[bateaux[i].X][bateaux[i].Y - j] = PLEINE;
                break;
            case GAUCHE:
                if ((bateaux[i].X + j) >= 0)
                    plateau[bateaux[i].X + j][bateaux[i].Y] = PLEINE;
                break;
            }
        }
    }
}

int setUp_testPosition(bateau_t bateaux)
{
    switch(bateaux.orientation)
    {
    case BAS:
        for(char j=0; j<bateaux.lenght; j++)
        {
            if(bateaux.Y+j > 7)
            {
                if(plateau[bateaux.X][bateaux.Y+j -7]== PLEINE)
                {
                    return 1;
                }
            }
            else if(plateau[bateaux.X][bateaux.Y+j]== PLEINE)
            {
                return 1;
            }

        }
        break;
    case HAUT:
        for(char j=0; j<bateaux.lenght; j++)
        {
            if(bateaux.Y-j <0)
            {
                if(plateau[bateaux.X][bateaux.Y-j -7]== PLEINE)
                {
                    return 1;
                }
            }
            else if(plateau[bateaux.X][bateaux.Y-j]== PLEINE)
            {
                return 1;
            }
        }
        break;
    case GAUCHE:
        for(char j=0; j<bateaux.lenght; j++)
        {
            if(bateaux.X+j > 7)
            {
                if(plateau[bateaux.X+j-7][bateaux.Y]== PLEINE)
                {
                    return 1;
                }
            }
            else if(plateau[bateaux.X+j][bateaux.Y]== PLEINE)
            {
                return 1;
            }
        }
        break;
    case DROITE:

        for(char j=0; j<bateaux.lenght; j++)
        {
            if(bateaux.Y-j < 7)
            {
                if(plateau[bateaux.X-j+7][bateaux.Y]== PLEINE)
                {
                    return 1;
                }
            }
            else if(plateau[bateaux.X-j][bateaux.Y] == PLEINE)
            {
                return 1;
            }
        }
        break;
    }
    return 0;
}

void set_up_matrix(void)
{
    matrice= matrix_spi_create(0,1);
    matrix_eteindre(matrice);
    matrix_spi_led_on(matrice, 7, 0);
    matrix_spi_show(matrice);
    matrix_keyboard_init();
}


void matrix_eteindre(Matrix_Spi *matrice)
{
    for(int y=0; y<8; y++)
    {
        for(int i=0; i<8; i++)
        {
            matrix_spi_led_off(matrice, i, y);
        }
    }

}

void setUp_affiche(bateau_t bateaux[])
{
    printf("+------------------+\n");
    for (unsigned char i=0; i<6; i++)
    {
        printf("| nom = %10s |\n",bateaux[i].nom);
        printf("| pos X = %8d |\n",bateaux[i].X);
        printf("| pos Y = %8d |\n",bateaux[i].Y);
        printf("| orientation = %2d |\n",bateaux[i].orientation);
        printf("| taille = %7d |\n",bateaux[i].lenght);
        printf("+------------------+\n");
    }

    printf("+!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!-+\n");
    setUp_affiche_bateau(&bateaux[0]);
    setUp_affiche_bateau(&bateaux[1]);
    setUp_affiche_bateau(&bateaux[2]);
    setUp_affiche_bateau(&bateaux[3]);
    setUp_affiche_bateau(&bateaux[4]);
    setUp_affiche_bateau(&bateaux[5]);
}
void setUp_affiche_bateau(bateau_t *bateau)
{
    switch(bateau->orientation)
    {
    case HAUT:
        for(int i =0; i<bateau->lenght; i++)
        {
            matrix_spi_led_on(matrice,bateau->X,bateau->Y-i);
        }
        break;
    case BAS:
        for(int i =0; i<bateau->lenght; i++)
        {
            matrix_spi_led_on(matrice,bateau->X,bateau->Y+i);
        }
        break;
    case GAUCHE:
        for(int i =0; i<bateau->lenght; i++)
        {
            matrix_spi_led_on(matrice,bateau->X+i,bateau->Y);
        }
        break;
    case DROITE:
        for(int i =0; i<bateau->lenght; i++)
        {
            matrix_spi_led_on(matrice,bateau->X-i,bateau->Y);
        }
        break;
    }
    matrix_spi_show(matrice);
}

