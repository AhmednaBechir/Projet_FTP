#ifndef __FONCTION_TRANSFERT_H__
#define __FONCTION_TRANSFERT_H__
#include "configuration.h"

extern request_t requette;
extern slave_response_t slave_response;
extern master_response_t master_reponse;


void hton_request(request_t *req);
void ntoh_request(request_t *req);
void hton_slave_response(slave_response_t *resp);
void ntoh_slave_response(slave_response_t *resp);
void hton_master_response(master_response_t *resp);
void ntoh_master_response(master_response_t *resp);

void Receive_master_response(int clientfd);
void Envoi_requette(const char * file_name, enum typereq_t type_request,int resume, int clientfd);
void Receive_File(int clientfd,int resume);
/*-----------------------------------------------------------------------*/
void write_log(int log_fd,char *nom_fichier , int resume);

int log_file_exists();

void resume_Read_log(int client_fd);

void check_log(int client_fd);
#endif