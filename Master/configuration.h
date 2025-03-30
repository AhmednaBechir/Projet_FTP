#ifndef __CONFIGURATION_H__
#define __CONFIGURATION_H__

#include "csapp.h"

/* slaves listen on port : Base_Slave_Port+number_of_slave, so for exemple if Base_Slave_Port is 5000 and the slave is number 4 he should listen on port 5003 since the slave numbers start at 0 
and since all the servers and clients run on the same machine, the ip adress is always the same.*/
#define local_machine_ip_adress "127.0.0.1"
#define Base_Slave_Port 6000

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