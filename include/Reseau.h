#ifndef RESEAU_H
#define RESEAU_H

//fichiers de base du c
//#include <winsock2.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h> /* close */
#include <netdb.h> /* gethostbyname */
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define closesocket(s) close(s)
#include <string.h>
//nos fichiers
#include <Define.h>

#define PORT 5000

void envoieCoup(unsigned char X, unsigned char Y);
void envoieResultat(case_t resultat);
transmission_t receptionCoup(void);
case_t receptionResultat(void);

void InitReseau(void);
void erreur(const char* location);
void ExitServeur(void);
struct sockaddr_in addrServer, addrClient;

#endif
