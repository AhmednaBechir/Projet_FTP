
#include "configuration.h"
#include <sys/time.h>
#include "csapp.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef LOG_FILE
    #define LOG_FILE ""
#endif
#ifndef CLIENT_FILE
    #define CLIENT_FILE ""
#endif


void hton_request(request_t *req) {
    req->type_request = htonl(req->type_request);
    // No need to convert strings
}

void ntoh_request(request_t *req) {
    req->type_request = ntohl(req->type_request);
}

void hton_response(response_t *resp) {
    resp->taille_reponse = htonl(resp->taille_reponse);
    resp->code_retour = htonl(resp->code_retour);
}

void ntoh_response(response_t *resp) {
    resp->taille_reponse = ntohl(resp->taille_reponse);
    resp->code_retour = ntohl(resp->code_retour);
}

request_t requette;
response_t response;

char Client_log[] = LOG_FILE; //ignorer l'erreur
char client_files_path[] = CLIENT_FILE;//ignorer l'erreur

char complete_file_path[MAX_NAME_LEN + sizeof(client_files_path) + 1];
static const size_t taille_requette=sizeof(request_t);
static const size_t taille_reponse_structure=sizeof(response_t);

void Envoi_requette(const char * file_name, enum typereq_t type_request,int resume, int clientfd) {
    char buf[MAXLINE];

    strncpy(requette.nom_request, file_name, MAX_NAME_LEN - 1);
    requette.nom_request[MAX_NAME_LEN - 1] = '\0';

    requette.type_request = type_request;
    requette.resume=resume;
    // Convert to network byte order
    hton_request(&requette);
    memcpy(buf, &requette, taille_requette);
    Rio_writen(clientfd, buf, taille_requette);
}

void write_log(int log_fd,char *nom_fichier , int resume){
    int x=strlen(nom_fichier);
    rio_writen(log_fd,&x,sizeof(int));
    rio_writen(log_fd,nom_fichier,x );
    rio_writen(log_fd,&resume,sizeof(int));
}

void Receive_File(int clientfd,int resume) {
    int bytes_read;
    int total_bytes_read = 0;
    char buf[MAXLINE];
    int nombre_des_morceaux;
    struct timeval start, end;
    int fichier_log;

    
    // Start time
    gettimeofday(&start, NULL);
    

    bytes_read = Rio_readn(clientfd, buf, taille_reponse_structure);
    if (bytes_read == taille_reponse_structure) {
        // Convert from network byte order
        memcpy(&response, buf, taille_reponse_structure);
        ntoh_response(&response);
    }
    int new_file_descriptor;
    switch (response.code_retour) {
        case 400:
            printf("400: Request incorrect, not processed by server\n\n");
            return;
        case 404:
            printf("404: File Not Found\n\n");
            return;
        case 500:
            printf("500: Server Error\n\n");
            return;

        case 0:
            char *file_buffer = malloc(response.taille_reponse);
            if (!file_buffer) {
                fprintf(stderr, "Memory allocation failed\n");
                return;
            }
            
            // Add the client files path to the empty complete file path
            memset(complete_file_path, 0, sizeof(complete_file_path));
            strncpy(complete_file_path, client_files_path, sizeof(complete_file_path) - 1);
            strcat(complete_file_path, requette.nom_request);

            // Création d'un log
            fichier_log=Open(LOG_FILE,O_WRONLY | O_CREAT |O_TRUNC, 0644);
            int resume_val=0;
            char * nom_fichier = requette.nom_request;

            write_log(fichier_log,nom_fichier,resume_val);
            Close(fichier_log);
            // Save file locally
            if(resume==0){                    
                printf("création du fichier télécharger\n");
                new_file_descriptor = Open(complete_file_path, O_WRONLY | O_CREAT | O_TRUNC , 0644);
            }else{
                printf("complétion du fichier télécharger\n");
                new_file_descriptor = Open(complete_file_path, O_WRONLY | O_APPEND ,0644);
                resume=requette.resume;
            }
            
            
            // Calculate number of chunks
            nombre_des_morceaux = (response.taille_reponse + taille_morceaux - 1) / taille_morceaux;

            #ifdef SLOW
                int value = rand()%nombre_des_morceaux;
                printf("valeur d'arret %d\n",value);
            #endif

            for (int i = 0; i < nombre_des_morceaux; i++) {

            #ifdef SLOW
                if (i == value){
                    printf("Ctrl+C pour tester la gestion d'interruption du CLient\n");
                    scanf("Tape pour continuer");
                }
            #endif
                // Calculating bytes to read for this chunk
                int chunk_size ;
                if (i == nombre_des_morceaux - 1) 
                    chunk_size = (response.taille_reponse % taille_morceaux) ;// Last chunk
                else
                    chunk_size = taille_morceaux; 

                // Ensuring chunk_size is not zero                
                if (chunk_size == 0)
                    chunk_size = taille_morceaux ; // edge case for when file size is multiple de la taile des morceaux

                bytes_read = Rio_readn(clientfd, file_buffer + total_bytes_read, chunk_size);

                resume_val+= bytes_read;
                fichier_log=Open(LOG_FILE,O_WRONLY | O_TRUNC, 0644);
                write_log(fichier_log,requette.nom_request,resume_val);
                Close(fichier_log);

                if (bytes_read != chunk_size) {
                    perror("Error reading file chunk");
                    break;
                }

                total_bytes_read += bytes_read;

                // Write the chunk to file
                Rio_writen(new_file_descriptor, file_buffer + total_bytes_read - bytes_read, bytes_read); 

            }

            Close(new_file_descriptor);
            

            remove(LOG_FILE);

            gettimeofday(&end, NULL);
            double time_taken = (end.tv_sec - start.tv_sec) + 
                                (end.tv_usec - start.tv_usec) / 1000000.0;
            double kbytes_per_sec = (total_bytes_read / 1024.0) / time_taken;
            
            printf("File received successfully:\n");
            printf("- Bytes received: %d\n", total_bytes_read);
            printf("- Total file size: %d\n", response.taille_reponse);
            printf("- Time taken: %.2f seconds\n", time_taken);
            printf("- Transfer speed: %.2f KB/s\n\n", kbytes_per_sec);

            free(file_buffer);
            break;
    }
}

int log_file_exists() {

    int log_fd = open(LOG_FILE,  O_RDONLY, 0644);
    if(log_fd < 0) {
        return 0; 
    }
    else {
        return 1;
    }

    Close(log_fd);
}

void resume_Read_log(int client_fd){
    int log_fd =open(LOG_FILE, O_RDONLY,0644);
    if (log_fd == -1) {
        perror("Erreur ouverture log file");
        return;
    }

    char nom_request[MAX_NAME_LEN];
    int taille_nom;
    int resume;
    
    ssize_t n = rio_readn(log_fd,&taille_nom,sizeof(int));
    if (n != sizeof(int)) {
        printf("erreur_value n =%ld\n",n);
        perror("Erreur lecture nom_request\n");
        close(log_fd);
        return;
    }

    n = rio_readn(log_fd,nom_request,taille_nom);
    printf("n =%ld\n",n);
    if (n != taille_nom) {
        perror("Erreur lecture nom_request\n");
        close(log_fd);
        return;
    }
    nom_request[taille_nom]='\0';

    n = rio_readn(log_fd,&resume,sizeof(int));
    if (n != sizeof(int)) {
        perror("Erreur lecture resume");
        close(log_fd);
        return;
    }

    printf("nombre d'octet lus dans le fichier %s est %d\n",nom_request,resume);
    Envoi_requette(nom_request, GET,resume, client_fd);
    Receive_File(client_fd,1);
    
    close(log_fd);
}


void check_log(int client_fd){
    if(log_file_exists()){
        resume_Read_log(client_fd);
        remove(LOG_FILE);
    }
}


int main(int argc, char **argv)
{
    #ifdef SLOW
        srand( time( NULL ) );
    #endif
    
    int clientfd;
    char *host;

    char *line = NULL;
    size_t len = 0;
    int read;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <host> \n", argv[0]);
        exit(0);
    }
    host = argv[1];

    /*
     * Note that the 'host' can be a name or an IP address.
     * If necessary, Open_clientfd will perform the name resolution
     * to obtain the IP address.
     */
    clientfd = Open_clientfd(host, Port);
    
    check_log(clientfd);
    /*
     * At this stage, the connection is established between the client
     * and the server OS ... but it is possible that the server application
     * has not yet called "Accept" for this connection
     */
    printf("client connected to the Server\n"); 
    while (1) {
        printf("Enter a file name (or 'bye' to exit): ");
        read = getline(&line, &len, stdin);
        if (read == -1) {
            perror("Error reading input");
            return 1;
        }

        // Remove newline (if present)
        if (read > 0 && line[read - 1] == '\n') {
            line[read - 1] = '\0';
        }

        // Check for exit command wether lower or upper case
        if (strcmp(line, "bye") == 0 || strcmp(line, "BYE") == 0) {
            printf("Goodbye!\n");
            free(line);  // Don't forget to free allocated memory

            // Commande BYE
            Envoi_requette(line, BYE,0, clientfd);

            break;  // Exit the loop
        }

        // If not "bye", treat as file name for GET request
        printf("\nGET: %s\n", line);
        // Commande GET
        Envoi_requette(line, GET,0, clientfd);
        Receive_File(clientfd,0);
    }

    Close(clientfd);

    exit(0);
}
