#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

/*
steps
1.getaddr
2.socket
3.bind
4.receivefrom and sendto
5.close
*/

int main() {
    struct addrinfo hints, *server;
    struct sockaddr client;
    socklen_t client_len;
    int r,sockfd;
    const char *buffer = "UDP Server says \"Hello!\"\n";
    const int size = 1024;
	char input[size];

    memset(&hints,0,sizeof(struct addrinfo));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_flags = AI_PASSIVE;

    r=getaddrinfo(0,"8080",&hints,&server);
    if(r!=0) {
        perror("failed");
        exit(1);
    }
    /*Configuring a socket*/
    sockfd = socket(
        server->ai_family,
        server->ai_socktype,
        server->ai_protocol
    );
    if(sockfd == -1) {
        perror("failed");
        exit(1);
    }

    /*Binding*/
    r = bind(sockfd,server->ai_addr,server->ai_addrlen);
    if(r==-1) {
        perror("failed");
        exit(1);
    }

    puts("UDP is listening");
    client_len = sizeof(struct sockaddr);
    r = recvfrom(
        sockfd,
        input,
        size,
        0,
        &client,
        &client_len
    );
    if(r==-1) {
        perror("failed");
        exit(1);
    }

    r=sendto(
        sockfd,
        buffer,
        strlen(buffer),
        0,
        &client,
        client_len
    );
    if(r==-1) {
        perror("failed");
        exit(1);
    }
    freeaddrinfo(server);
    close(sockfd);
    return(0);
}