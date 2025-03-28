#ifndef __FONCTION_TRANSFERT_H__
#define __FONCTION_TRANSFERT_H__
#include "configuration.h"

void hton_request(request_t *req);
void ntoh_request(request_t *req);
void hton_response(response_t *resp);
void ntoh_response(response_t *resp);
void Envoi_requette(const char * file_name, enum typereq_t type_request,int resume, int clientfd);
void Receive_File(int clientfd,int resume);
/*-----------------------------------------------------------------------*/
void write_log(int log_fd,char *nom_fichier , int resume);

int log_file_exists();

void resume_Read_log(int client_fd);

void check_log(int client_fd);
#endif