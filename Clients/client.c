/*
 * echoclient.c - An echo client
 */
#include "configuration.h"

void Request_File(const char * file_name, enum typereq_t type_request, int clientfd) {

    char buf[MAXLINE] ;
    request_t requette;
    strncpy(requette.nom_request, file_name, MAX_NAME_LEN - 1);
    requette.nom_request[MAX_NAME_LEN - 1] = '\0'; // Ensure null termination
    requette.type_request = GET;

    memcpy(buf, &requette, taille_requette);
    Rio_writen(clientfd, buf, taille_requette);

}

void Receive_File( int clientfd) {
    response_t response;
    int n;
    
    char buf[MAXLINE];
    
    n = Rio_readn(clientfd, buf, taille_repsonse);
        if (n==taille_repsonse)
        {
            // Cast the buffer to the response_t structure
            memcpy(&response, buf, taille_repsonse);
        }

     switch (response.code_retour) {
        case 404 :
            printf("%d File Not Found\n", response.code_retour);
            break;
        case 400 :
                printf("%d Your request is incorrect : non traite par le serveur\n", response.code_retour);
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
    //port = atoi(argv[2]);

    printf("Enter a file name: ");
    read = getline(&line, &len, stdin);
    if (read == -1) {
        perror("Error reading input");
        return 1;
    }

    // Remove newline (if present)
    if (line[read - 1] == '\n')
        line[read - 1] = '\0';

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
    printf("client connected to server OS\n"); 
    
 
    Request_File(line, GET, clientfd);

    Receive_File(clientfd);

    Close(clientfd);
    exit(0);
}
