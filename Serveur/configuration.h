

#include "csapp.h"

#define Port 3333
#define MAX_NAME_LEN 256
#define Morceaux 10
#define NPROC 2

#define SUCCESS 1
#define ERREUR 0



pid_t pids[NPROC];

enum typereq_t {
    GET,
    PUT,
    LS
} ;

typedef struct request_t {
    enum typereq_t type_request ;
    char nom_request[MAX_NAME_LEN];
} request_t;


typedef struct response_t {
    int taille_reponse;
    char morceaux[Morceaux];
    int code_retour;
} response_t;