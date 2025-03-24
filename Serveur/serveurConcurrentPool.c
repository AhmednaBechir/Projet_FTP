/*
 * echoserveri.c - An iterative echo server
 */

#include "configuration.h"

char complete_file_path[] = "Serveur/Server_Files/";

void sigchld_handler(int sig) {
    pid_t pid;
    int status;
    while ((pid = waitpid(-1, &status, WNOHANG )) > 0) {

    }
}

void sigint_handler(int sig) {
    for (size_t i = 0; i < NPROC; i++) {
        Kill(pids[i], SIGKILL);
    }

}

void Server_Body(int connfd) {
    // check if the client request is of type GET and treat it, becaus eother types arent treated for now
    request_t requette;
    int n;
    int fd_fichier_envoyer;
    char buf[MAXLINE];
    
    n = Rio_readn(connfd, buf, taille_requette);
        if (n==taille_requette)
        {
            // Cast the buffer to the request_t structure
            memcpy(&requette, buf, taille_requette);
        }
        

    response_t reponse;
    // we check if the type of requette is valid, and if it is we do le traitement selon its type
    switch (requette.type_request) {
        
        case GET :

            // add the file path to the file name received from the client
            strcat(complete_file_path, requette.nom_request);

            // try opening the file
            fd_fichier_envoyer = open(complete_file_path, O_RDONLY);

            if (fd_fichier_envoyer < 0 && errno == ENOENT) // we couldnt open the file BECAUSE it doesnt exist
            {   
                // this is so i know whats the problem if there ever was any
                perror("open failed"); // Prints "open failed: No such file or directory"
                reponse.code_retour = 404; // to say that the file doesnt exists
                reponse.taille_reponse =0;
            }
            else {    
                reponse.taille_reponse = lseek(fd_fichier_envoyer, 0, SEEK_END); // Jump to end, return position (size)
                if ( reponse.taille_reponse == -1) {
                    perror("lseek failed");
                    close(fd_fichier_envoyer);
                    
                }

                // Reset file offset to start (so i can start senidng from the begining)
                lseek(fd_fichier_envoyer, 0, SEEK_SET);
            }   
            char buf[MAXLINE] ;
            memcpy(buf, &reponse, taille_repsonse);
            Rio_writen(connfd, buf, taille_repsonse);

            break;
        case PUT :
            // non gerer pour le moment
            break;
        case LS :
            // non gerer pour le moment
            break;    
        
        default:
            //dire au client that his requette type deosnt exist
            reponse.code_retour = 400;
            break;
    }
}

/* 
 * Note that this code only works with IPv4 addresses
 * (IPv6 is not supported)
 */
int main(int argc, char **argv)
{
    //pid_t pid_pere = getpid();
    Signal(SIGCHLD, sigchld_handler);
    int listenfd, connfd;
    socklen_t clientlen;
    struct sockaddr_in clientaddr;
    char client_ip_string[INET_ADDRSTRLEN];
    char client_hostname[MAX_NAME_LEN];

    
    clientlen = (socklen_t)sizeof(clientaddr);
    listenfd = Open_listenfd(Port);

    for (size_t i = 0; i < NPROC; i++)
    {
        pids[i]= Fork();
        if (pids[i]==0)
        {
            break;
        }
        
    }
    

    while (1) {
        

        while ((connfd = accept(listenfd, (SA *)&clientaddr, &clientlen)) <0) ;
        /* determine the name of the client */
        Getnameinfo((SA *) &clientaddr, clientlen,
                    client_hostname, MAX_NAME_LEN, 0, 0, 0);
        
        /* determine the textual representation of the client's IP address */
        Inet_ntop(AF_INET, &clientaddr.sin_addr, client_ip_string,
                INET_ADDRSTRLEN);
        
        printf("server connected to %s (%s)\n", client_hostname,
            client_ip_string);

        Server_Body(connfd);

        Close(connfd);           
        
    }
         
}

