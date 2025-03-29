#include "fonction_transfert.h"

int main(int argc, char **argv)
{
    #ifdef SLOW
        srand( time( NULL ) );
    #endif
    
    int master_client_fd;
    int slave_client_fd;    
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

    // connecting to the master in order to get the port and ip adress of the slave that will actually execute our request 
    master_client_fd = Open_clientfd(host, Port); 
    
    // receive the ip adress and port of the slave from the master
    Receive_master_response(master_client_fd);

    Close(master_client_fd);

    // connecting to the slave server that will actually execute the request
    slave_client_fd = Open_clientfd(master_reponse.ip_adress, master_reponse.port); 

    // checking wether a previous download has been interrupted and resume it if so
    check_log(slave_client_fd);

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
            Envoi_requette(line, BYE,0, slave_client_fd);

            break;  // Exit the loop
        }

        // If not "bye", treat as file name for GET request
        printf("\nGET: %s\n", line);
        // Commande GET
        Envoi_requette(line, GET, 0, slave_client_fd);
        Receive_File(slave_client_fd, 0);
    }

    Close(slave_client_fd);

    exit(0);
}
