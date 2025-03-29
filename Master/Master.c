#include "configuration.h"

static const size_t taille_master_reponse_structure = sizeof(master_response_t);

void hton_master_response(master_response_t *resp) {
    resp->port = htonl(resp->port);
}
void ntoh_master_response(master_response_t *resp) {
    resp->port = ntohl(resp->port);
}

void sigchld_handler(int sig) {
    pid_t pid;
    int status;
    while ((pid = waitpid(-1, &status, WNOHANG )) > 0);
}

int Connecting_master_to_all_slaves() {
    int connxfd;
    int port = 5200; /* slaves listen on port : 5000+number_of_slave, so for exemple slave 4 should listen on port 5003 since the slave numbers start at 0 
                        and since all the servers and clients run on the same machine, the ip adress is always the same.*/

    for(int i=0; i< NB_SLAVES; i++) {                    
        connxfd = open_clientfd(local_machine_ip_adress, port + i);  // le nombre de port de chaque esclave est : le nombre de port de base + le nombre d'esclave
        if(connxfd > 0) {
            // recuperer et garder les informations necessaires a la connexion d'un client avec ce serveur esclave
            strcpy(slaves[i].ip_adress, local_machine_ip_adress);
            slaves[i].port = port + i;

            Close(connxfd); // fermer la connexion entre le maitre et cet esclave

        } else { // on a pas pu connecter le master a un des ses esclaves
            return 0;
        }
    }

    return 1;
}

void Master_Body(int connfd) {
    char buf[MAXLINE];
    
    master_response_t master_reponse;

    strcpy(master_reponse.ip_adress , slaves[current_slave_index].ip_adress);
    master_reponse.port = slaves[current_slave_index].port;

    // Convert to network byte order before sending
    hton_master_response(&master_reponse);
    
    memcpy(buf, &master_reponse, taille_master_reponse_structure);
    Rio_writen(connfd, buf, taille_master_reponse_structure);
}


/* 
 * Note that this code only works with IPv4 addresses
 * (IPv6 is not supported)
 */
int main(int argc, char **argv)
{
    Signal(SIGCHLD, sigchld_handler);
    int listenfd, connfd;
    socklen_t clientlen;
    struct sockaddr_in clientaddr;
    char client_ip_string[INET_ADDRSTRLEN];
    char client_hostname[MAX_NAME_LEN];
    pid_t pid_executant;

    if(!Connecting_master_to_all_slaves()) { //the master couldnt connect to one of his slaves which means that the program should stop 

        const char *error_msg = "\nOne of the slave servers is down, make sure all slave servers are online before launching the master server.\n";
        write(STDERR_FILENO, error_msg, strlen(error_msg));
        
        //the master is stopped because it shouldnt be able to respond to a client until it establishes a connexion with all its slaves which is impossible now*/
        exit(0);
    }
    
    clientlen = (socklen_t)sizeof(clientaddr);

    listenfd = Open_listenfd(Port);
    while (1) {
        connfd = Accept(listenfd, (SA *)&clientaddr, &clientlen);
        
        // pour respecter les regles du Round-Robin
        current_slave_index++;
        current_slave_index = current_slave_index % NB_SLAVES;

        pid_executant = Fork();

        if (pid_executant == 0) {   // le fils executant
            Close(listenfd);
            /* determine the name of the client */
            Getnameinfo((SA *) &clientaddr, clientlen,
                        client_hostname, MAX_NAME_LEN, 0, 0, 0);
            
            /* determine the textual representation of the client's IP address */
            Inet_ntop(AF_INET, &clientaddr.sin_addr, client_ip_string,
                    INET_ADDRSTRLEN);
            
            printf("Master connected to %s (%s)\n", client_hostname,
                client_ip_string);

            Master_Body(connfd);

            Close(connfd);
            exit(0);
        }
        
        Close(connfd);       
    }

}