
#include "configuration.h"
#include <sys/time.h>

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

char client_files_path[] = "Clients/Client_Files/";
char complete_file_path[MAX_NAME_LEN + sizeof(client_files_path) + 1];



void Request_File(const char * file_name, enum typereq_t type_request, int clientfd) {
    char buf[MAXLINE];

    strncpy(requette.nom_request, file_name, MAX_NAME_LEN - 1);
    requette.nom_request[MAX_NAME_LEN - 1] = '\0';

    requette.type_request = GET;

    // Convert to network byte order
    hton_request(&requette);
    memcpy(buf, &requette, taille_requette);
    Rio_writen(clientfd, buf, taille_requette);
}

void Receive_File(int clientfd) {
    int bytes_read;
    char buf[MAXLINE];
    time_t start, end;

    
    // Start time
    time(&start);

    bytes_read = Rio_readn(clientfd, buf, taille_reponse_structure);
    if (bytes_read == taille_reponse_structure) {
        // Convert from network byte order
        memcpy(&response, buf, taille_reponse_structure);
        ntoh_response(&response);
    }

    switch (response.code_retour) {
        case 400:
            printf("400: Request incorrect, not processed by server\n");
            return;
        case 404:
            printf("404: File Not Found\n");
            return;
        case 500:
            printf("500: Server Error\n");
            return;

        case 0:
            char *file_buffer = malloc(response.taille_reponse);
            if (!file_buffer) {
                fprintf(stderr, "Memory allocation failed\n");
                return;
            }
            
            bytes_read = Rio_readn(clientfd, file_buffer, response.taille_reponse);
            
            time(&end);
            
            // i have to change the way i measure time because this measurement is in 1 second precision and the transfers take less then a second so it shows me 0.
            double time_taken = difftime(end, start);
            double kbytes_per_sec;
            if(time_taken > 0) 
                kbytes_per_sec = (bytes_read / 1024.0) / time_taken ;
            else
                kbytes_per_sec = 0;
            
            
            if (bytes_read == response.taille_reponse) {
                // Add the client files path to the empty complete file path
                strcat(complete_file_path, client_files_path);
                strcat(complete_file_path, requette.nom_request);
                
                // Save file locally                    
                int new_file_descriptor = Open(complete_file_path, 
                    O_WRONLY | O_CREAT | O_TRUNC | O_RDONLY, 0644);
                
                if (new_file_descriptor > 0) {
                    Rio_writen(new_file_descriptor, file_buffer, response.taille_reponse);
                    Close(new_file_descriptor);
                    
                    printf("File received successfully:\n");
                    printf("- Bytes received: %d\n", bytes_read);
                    printf("- Time taken: %.2f seconds\n", time_taken);
                    printf("- Transfer speed: %.2f KB/s\n", kbytes_per_sec);
                }                    
            }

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
    
    printf("Enter a file name: ");
    read = getline(&line, &len, stdin);
    if (read == -1) {
        perror("Error reading input");
        return 1;
    }

    // Remove newline (if present)
    if (line[read - 1] == '\n')
        line[read - 1] = '\0';

 
    Request_File(line, GET, clientfd);

    Receive_File(clientfd);

    Close(clientfd);
    exit(0);
}
