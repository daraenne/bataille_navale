#ifndef DEFINE_H
#define DEFINE_H

typedef enum {HAUT,BAS,GAUCHE,DROITE}orientation_t;
typedef enum {VIDE=0,PLEINE=1,EXPLOSE=2}case_t;
typedef enum {Init,Tour,Verif,FinTour,Fin}etat_t;

typedef struct{
    unsigned char X;
    unsigned char Y;
}transmission_t;

typedef struct {
	char* nom;
    unsigned char lenght;
	unsigned char lenght2;
    unsigned char X;
    unsigned char Y;
    unsigned char orientation;
}bateau_t;

#define t_espace    0x20
#define t_entree    0xD
#define t_haut      0x48
#define t_gauche    0x4B
#define t_droite    0x4D
#define t_bas       0x50
#define NB_BATEAU   6


#endif //!DEFINE_H
