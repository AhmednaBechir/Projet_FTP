
#include "csapp.h"
#include <arpa/inet.h>

#define Port 3333
#define MAX_NAME_LEN 256
#define taille_morceaux 16384     // 16 Kib
#define NPROC 2

enum typereq_t {
    GET,
    PUT,
    LS,
    BYE  // Added to support multiple requests per connection
} ;

typedef struct request_t {
    enum typereq_t type_request;
    char nom_request[MAX_NAME_LEN];
} request_t;

typedef struct response_t {
    int taille_reponse;  // Total size of file/response
    int code_retour;     // Success/error code
} response_t;

// Network byte order conversion functions
void hton_request(request_t *req);
void ntoh_request(request_t *req);
void hton_response(response_t *resp);
void ntoh_response(response_t *resp);

#define taille_requette sizeof(request_t)
#define taille_reponse_structure sizeof(response_t)

pid_t pids[NPROC];

