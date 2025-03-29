#ifndef __CONFIGURATION_H__
#define __CONFIGURATION_H__

#include "csapp.h"

#define Port 3366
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
    int resume;
} request_t;

typedef struct slave_response_t {
    int taille_reponse;  // Total size of file/response
    int code_retour;     // Success/error code
} slave_response_t;

typedef struct master_response_t {
    char ip_adress[MAX_NAME_LEN];  
    int port;
} master_response_t;

// Network byte order conversion functions
void hton_request(request_t *req);
void ntoh_request(request_t *req);
void hton_response(slave_response_t *resp);
void ntoh_response(slave_response_t *resp);


#endif