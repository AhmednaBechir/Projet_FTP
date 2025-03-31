#include "configuration.h"
#include "csapp.h"
#include <arpa/inet.h>

static const size_t taille_requette= sizeof(request_t);
static const size_t taille_slave_reponse_structure = sizeof(slave_response_t);
pid_t pids[NPROC];

void hton_request(request_t *req) {
    req->type_request = htonl(req->type_request);
    // No need to convert strings
    req->resume = htonl(req->resume);
}

void ntoh_request(request_t *req) {
    req->type_request = ntohl(req->type_request);
    req->resume = ntohl(req->resume);
}

void hton_slave_response(slave_response_t *resp) {
    resp->taille_reponse = htonl(resp->taille_reponse);
    resp->code_retour = htonl(resp->code_retour);
}

void ntoh_slave_response(slave_response_t *resp) {
    resp->taille_reponse = ntohl(resp->taille_reponse);
    resp->code_retour = ntohl(resp->code_retour);
}


char server_files_path[] = "Slaves/Serveur_file/";
char complete_file_path[MAX_NAME_LEN + sizeof(server_files_path) +1];


void sigchld_handler(int sig) {
    pid_t pid;
    int status;
    while ((pid = waitpid(-1, &status, WNOHANG )) > 0);
}


void sigint_handler(int sig) {
    for (size_t i = 0; i < NPROC; i++) {
        Kill(-getpid(), SIGKILL);
    }
}


void Server_Body(int connfd) {
    request_t requette;
    int n;
    int fd_fichier_envoyer;
    char buf[MAXLINE];
    int nombre_des_morceaux;
    
    while (1) {  // Allow multiple requests per connection
        // receive the request from a client
        n = rio_readn(connfd, buf, taille_requette);
        if (n != taille_requette) {
            return;  // client socket closed
        }

        memcpy(&requette, buf, taille_requette);
        // Convert from network byte order        
        ntoh_request(&requette);

        slave_response_t slave_reponse;
        switch (requette.type_request) {
            case GET:
                printf("A request was sent to the Slave for the file named : %s\n", requette.nom_request);

                // Reset path buffer  
                memset(complete_file_path, 0, sizeof(complete_file_path));  
                // Copy base dir into the the path buffer(safe length)  
                strncpy(complete_file_path, server_files_path, sizeof(complete_file_path) - 1);  
                // Append requested filename onto the buffer 
                strcat(complete_file_path, requette.nom_request);  

                fd_fichier_envoyer = open(complete_file_path, O_RDONLY);

                if (fd_fichier_envoyer < 0 && errno == ENOENT) {
                    perror("open failed");
                    slave_reponse.code_retour = 404;
                    slave_reponse.taille_reponse = 0;
                } else {    
                    struct stat file_stat;
                    if (stat(complete_file_path, &file_stat) == -1) {
                        perror("stat failed");
                        slave_reponse.code_retour = 404; // file not found error code
                        slave_reponse.taille_reponse = 0;
                    } else {                            
                        slave_reponse.taille_reponse = file_stat.st_size;
                        // only send the part that wasn't already downloaded
                        slave_reponse.taille_reponse -= requette.resume;
                        lseek(fd_fichier_envoyer, requette.resume, SEEK_SET);
                    }
                }   

                // Convert to network byte order before sending
                hton_slave_response(&slave_reponse);

                // send header to the client
                memcpy(buf, &slave_reponse, taille_slave_reponse_structure);
                n = rio_writen(connfd, buf, taille_slave_reponse_structure);
                if(n<=0) {
                     if(fd_fichier_envoyer > 0)
                            Close(fd_fichier_envoyer); 
                    return;
                }
                // Restore original values for local use
                ntoh_slave_response(&slave_reponse);

                // load the file in chuncks(morceaux)
                char *file_buffer = malloc(taille_morceaux);
                if (!file_buffer) {
                    Close(fd_fichier_envoyer);
                    slave_reponse.code_retour = 500;
                    continue;
                }

                slave_reponse.code_retour = 0; // code pour dire qu'il y a pas d'erreur

                // Calculate number of chunks
                nombre_des_morceaux = (slave_reponse.taille_reponse + taille_morceaux - 1) / taille_morceaux;

                for (int i = 0; i < nombre_des_morceaux; i++) {
                    // Calculating bytes to read for this chunk
                    int chunk_size ;
                    if (i == nombre_des_morceaux - 1) 
                        chunk_size = (slave_reponse.taille_reponse % taille_morceaux) ;// Last chunk
                    else
                        chunk_size = taille_morceaux; 

                    // Ensuring chunk_size is not zero                
                    if (chunk_size == 0)
                        chunk_size = taille_morceaux ; // edge case for when file size is multiple de la taile des morceaux
                    
                    // read the chunck into the buffer
                    n = Rio_readn(fd_fichier_envoyer, file_buffer, chunk_size);
                    
                    if (n != chunk_size) {
                        perror("Error reading file chunk");
                        break;
                    }
                    // send the chunck in the buffer to the client
                    n = rio_writen(connfd, file_buffer, chunk_size);
                    if(n<=0) {
                        if(fd_fichier_envoyer > 0)
                            Close(fd_fichier_envoyer); 

                        free(file_buffer);
                    }
                }
            
                
                if(fd_fichier_envoyer > 0)
                    Close(fd_fichier_envoyer);

                free(file_buffer);
                break;

            case BYE:
                // Client wants to end the connection
                return;

            case LS:
                // non traite encore par notre server
                break;  

            case PUT:
                // non traite encore par notre server
                break;            

            default:
                slave_reponse.code_retour = 400; // the code means the  Request is incorrect, not processed by server
                break;
        }
    }
}


/* 
 * Note that this code only works with IPv4 addresses
 * (IPv6 is not supported)
 */
int main(int argc, char **argv)
{

    Signal(SIGCHLD, sigchld_handler);
    Signal(SIGINT, sigint_handler);
    Signal(SIGPIPE, SIG_IGN);

    int listenfd, connfd, port;
    socklen_t clientlen;
    struct sockaddr_in clientaddr;
    char client_ip_string[INET_ADDRSTRLEN];
    char client_hostname[MAX_NAME_LEN];

    clientlen = (socklen_t)sizeof(clientaddr);

    if (argc != 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        exit(0);
    }
    // we prompt the user to give us a port number in the params of the program because we are trying to run multiple slave servers from the same machine, so we need different ports for each machine
    port = atoi(argv[1]);


    listenfd = Open_listenfd(port);

    // creer les processus fils du pool
    for (size_t i = 0; i < NPROC; i++) {
        pids[i]= Fork();
        if (pids[i]==0) {
            break;
        }    
    }
    

    while (1) {
        
        while ((connfd = accept(listenfd, (SA *)&clientaddr, &clientlen)) <0) ;
        // one of the proc will be the one to leave accept and execute this while the rest will keep on looping

        /* determine the name of the client */
        Getnameinfo((SA *) &clientaddr, clientlen,
                    client_hostname, MAX_NAME_LEN, 0, 0, 0);
        
        /* determine the textual representation of the client's IP address */
        Inet_ntop(AF_INET, &clientaddr.sin_addr, client_ip_string,
                INET_ADDRSTRLEN);
        
        printf("Slave connected to %s (%s)\n", client_hostname,
            client_ip_string);

        
        Server_Body(connfd);
                
        Close(connfd);           
        
        // when the client sends bye to close the connexion the proc will loop back to the begining and try to be the one to leave accept
    }
         
}

