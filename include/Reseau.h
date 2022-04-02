#ifndef RESEAU_H
#define RESEAU_H

//natif au c
    #include <string.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netdb.h>
//nos fichiers
    #include <Define.h>
//

#define PORT 5000
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define closesocket(s) close(s)

void envoieCoup(unsigned char X, unsigned char Y);
void envoieResultat(case_t resultat);
void envoieFinDePartie(unsigned char resultat);
transmission_t receptionCoup(void);
case_t receptionResultat(void);
unsigned char receptionFinDePartie(void);

void InitReseau(void);
void erreur(const char* location);
void ExitServeur(void);
struct sockaddr_in addrServer, addrClient;

#endif //!RESEAU_H
