/*
 * echoserveri.c - An iterative echo server
 */

#include "configuration.h"

void sigchld_handler(int sig) {
    pid_t pid;
    int status;
    while ((pid = waitpid(-1, &status, WNOHANG )) > 0) {

    }
}
void echo(int connfd);

void sigint_handler(int sig) {
    for (size_t i = 0; i < NPROC; i++) {
        Kill(pids[i], SIGKILL);
    }

}

void Server_Body(int connfd) {
    // check if the client request is of type GET and treat it, becaus eother types arent treated for now
    request_t requette;
    int n;
    int taille_requette = sizeof(request_t);
    char buf[MAXLINE];
    
     while ((n = Rio_readn(connfd, buf, taille_requette)) != 0) {
        if (n==taille_requette)
        {
            
        }
        
    }

    // we check if the type of requette is valid, and if it is we do le traitement selon its type
    switch (requette.type_request)
    {
    case GET :
        /* code */
        break;
    
    
    default:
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

        echo(connfd);
        Close(connfd);           
        
    }
         
}

