//fichiers de base du c
    #include <string.h>
    #include <stdio.h>
//nos fichiers
    #include <Define.h>
    #include <Reseau.h>
//

int socket_server,socket_client;
unsigned char isServeur;

void InitReseau(void) {
    struct sockaddr_in addrServer, addrClient;
    int ip_serveur_size;
    if(isServeur) {
        printf("Attente de connexion \n\n" );
        memset(&addrServer, 0, sizeof(addrServer));
        addrServer.sin_addr.s_addr  = htonl(INADDR_ANY);
        addrServer.sin_family       = AF_INET;
        addrServer.sin_port         = htons(PORT);
        socket_server = socket(AF_INET, SOCK_STREAM, 0);
        bind(socket_server, (const struct sockaddr *)&addrServer, sizeof(addrServer));
        printf("bind : %d \n",socket_server);
        listen(socket_server, 5);
        printf("listen \n");
        ip_serveur_size = sizeof(addrClient);
        socket_client = accept(socket_server,(struct sockaddr *)&addrClient,&ip_serveur_size);
        printf("Connecte au serveur \n" );
    }
    else {
        socket_client = socket(AF_INET, SOCK_STREAM, 0);
        printf("Connexion local host" );
        addrClient.sin_addr.s_addr  = inet_addr("192.168.13.243");
        addrClient.sin_family       = AF_INET;
        addrClient.sin_port         = htons(PORT);
        while(connect(socket_client,(const struct sockaddr *)&addrClient, sizeof(addrClient))!=0){};
        printf("Connecte au serveur \n" );
    }
}

void envoieCoup(unsigned char X,unsigned char Y) {
    transmission_t coup;
    coup.X = X;
    coup.Y = Y;
    send(socket_client,&coup,sizeof(coup),0);
}
void envoieResultat(case_t resultat) {
    send(socket_client,&resultat,sizeof(resultat),0);
}
void envoieFinDePartie(unsigned char resultat) {
    send(socket_client,&resultat,sizeof(resultat),0);
}

transmission_t receptionCoup(void) {
    transmission_t coup;
    recv(socket_client,&coup,sizeof(coup),0);
    return coup;
}
case_t receptionResultat(void) {
    case_t resultat;
    recv(socket_client,&resultat,sizeof(resultat),0);
    return resultat;
}
unsigned char receptionFinDePartie(void) {
    unsigned char resultat;
    recv(socket_client,&resultat,sizeof(resultat),0);
    return resultat;
}

void ExitServeur(void) {
    closesocket(socket_client);
    closesocket(socket_server);
    printf("close \n");
}
