#ifndef __CONFIGURATION_H__
#define __CONFIGURATION_H__

#include "csapp.h"

#define local_machine_ip_adress "127.0.0.1"
#define Port 3366
#define MAX_NAME_LEN 256

#define NB_SLAVES 2

typedef struct master_response_t {
    char ip_adress[MAX_NAME_LEN];  
    int port;
} master_response_t;

master_response_t slaves[NB_SLAVES];
int current_slave_index = -1;  // For Round-Robin selection

void hton_master_response(master_response_t *resp) ;
void ntoh_master_response(master_response_t *resp) ;

#endif