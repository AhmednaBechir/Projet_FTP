
#include "configuration.h"
#include <sys/time.h>
#include "csapp.h"
#include <arpa/inet.h>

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

char Client_log[] = "Clients/.Client_log.log";
char client_files_path[] = "Clients/Client_Files/";
char complete_file_path[MAX_NAME_LEN + sizeof(client_files_path) + 1];
static const size_t taille_requette=sizeof(request_t);
static const size_t taille_reponse_structure=sizeof(response_t);

#define log_file "Clients/Client_log.log"

int log_file_exists() {

    int log_fd = open(log_file,  O_WRONLY | O_CREAT | O_TRUNC | O_RDONLY, 0644);
    if(log_fd < 0) {
        return 0; 
    }
    else {
        return 1;
    }

    Close(log_fd);
}



void Envoi_requette(const char * file_name, enum typereq_t type_request, int clientfd) {
    char buf[MAXLINE];

    strncpy(requette.nom_request, file_name, MAX_NAME_LEN - 1);
    requette.nom_request[MAX_NAME_LEN - 1] = '\0';

    requette.type_request = type_request;

    // Convert to network byte order
    hton_request(&requette);
    memcpy(buf, &requette, taille_requette);
    Rio_writen(clientfd, buf, taille_requette);
}

void Receive_File(int clientfd) {
    int bytes_read;
    int total_bytes_read = 0;
    char buf[MAXLINE];
    int nombre_des_morceaux;
    struct timeval start, end;

    
    // Start time
    gettimeofday(&start, NULL);
    

    bytes_read = Rio_readn(clientfd, buf, taille_reponse_structure);
    if (bytes_read == taille_reponse_structure) {
        // Convert from network byte order
        memcpy(&response, buf, taille_reponse_structure);
        ntoh_response(&response);
    }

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

            // Save file locally                    
            int new_file_descriptor = Open(complete_file_path, 
            O_WRONLY | O_CREAT | O_TRUNC | O_RDONLY, 0644);
            

            // Calculate number of chunks
            nombre_des_morceaux = (response.taille_reponse + taille_morceaux - 1) / taille_morceaux;

            for (int i = 0; i < nombre_des_morceaux; i++) {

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
                
                if (bytes_read != chunk_size) {
                    perror("Error reading file chunk");
                    break;
                }

                total_bytes_read += bytes_read;

                // Write the chunk to file
                Rio_writen(new_file_descriptor, file_buffer + total_bytes_read - bytes_read, bytes_read); 

            }

            Close(new_file_descriptor);
            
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



int main(int argc, char **argv)
{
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
            Envoi_requette(line, BYE, clientfd);

            break;  // Exit the loop
        }

        // If not "bye", treat as file name for GET request
        printf("\nGET: %s\n", line);
        // Commande GET
        Envoi_requette(line, GET, clientfd);
        Receive_File(clientfd);
    }

    Close(clientfd);

    exit(0);
}
