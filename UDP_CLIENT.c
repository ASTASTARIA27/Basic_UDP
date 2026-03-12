#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

/*
steps
1.getaddrinfo
2.socket
3.sendto and receivefrom
4.close
*/

int main() {
    struct addrinfo hints, *host;
    int r,sockfd;
    const int size = 1024;
    char buffer[size];

    memset(&hints,0,sizeof(struct addrinfo));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    r = getaddrinfo(0,"8080",&hints,&host);
    if(r!=0) {
        perror("failed");
        exit(1);
    }
    /*configuring a socket*/
    sockfd = socket(
        host->ai_family,
        host->ai_socktype,
        host->ai_protocol
    );
    if(r==-1) {
        perror("failed");
        exit(1);
    }

    r=sendto(
        sockfd,
        "\n",
        1,
        0,
        host->ai_addr,
        host->ai_addrlen
    );

    r=recvfrom(
        sockfd,
        buffer,
        size,
        0,
        host->ai_addr,
        &host->ai_addrlen
    );

    buffer[r] = '\0';
	printf("%s",buffer);

    freeaddrinfo(host);
    close(sockfd);
    return(0);
}