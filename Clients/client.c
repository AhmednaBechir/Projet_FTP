
#include "configuration.h"

request_t requette;
response_t response;

char client_files_path[] = "Clients/Client_Files/";
char complete_file_path[MAX_NAME_LEN + sizeof(client_files_path) + 1];


void Request_File(const char * file_name, enum typereq_t type_request, int clientfd) {
    char buf[MAXLINE] ;

    strncpy(requette.nom_request, file_name, MAX_NAME_LEN - 1);
    requette.nom_request[MAX_NAME_LEN - 1] = '\0'; // Ensure null termination

    requette.type_request = GET;

    memcpy(buf, &requette, taille_requette);
    Rio_writen(clientfd, buf, taille_requette);
}


void Receive_File( int clientfd) {
    int bytes_read;
    char buf[MAXLINE];
    
    bytes_read = Rio_readn(clientfd, buf, taille_reponse_structure);
        if ( bytes_read == taille_reponse_structure ) {
            // Cast the buffer to the response_t structure
            memcpy(&response, buf, taille_reponse_structure);
        }

    switch (response.code_retour) {
        case 400 :
                printf("%d ta requette est incorrecte : non traite par le serveur\n", response.code_retour);
            break;  
        case 404 :
            printf("%d File Not Found\n", response.code_retour);
            break;
        case 500 :
                printf("%d Server Error\n", response.code_retour);
            break; 

        case 0 :
            // whats missing here is the netwrok to host and host to network conversion
                char *file_buffer = malloc(response.taille_reponse);
                if (!file_buffer) {
                    fprintf(stderr, "Memory allocation failed\n");
                    return;
                }
                
                bytes_read = Rio_readn(clientfd, file_buffer, response.taille_reponse);
                  
                if (bytes_read == response.taille_reponse) {
                    // add the client files path to the empty complete file path
                    strcat(complete_file_path, client_files_path);
                    // add the file name of la requette to the client files path creating the complete file path
                    strcat(complete_file_path, requette.nom_request);
                    
                    // Save file locally                    
                    int new_file_descriptor = Open(complete_file_path, O_WRONLY | O_CREAT | O_TRUNC | O_RDONLY, 0644);
                    
                    if (new_file_descriptor > 0) {
                        Rio_writen(new_file_descriptor, file_buffer, response.taille_reponse);
                        Close(new_file_descriptor);
                        printf("File received successfully: %d bytes\n", bytes_read);
                    }                    
                }

                free(file_buffer);
            break; 

        default:   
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
