#include "lab.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>
int endpoint(int server) {
    const char *s=getenv("GTP_PORT");
    char *end=NULL;
    long port=s ? strtol(s,&end,10) : 2152;
    if (port<1 || port>65535 || (end && *end)) {
        fprintf(stderr,"Invalid GTP_PORT\n");
        exit(1);
    }
    struct sockaddr_in addr={.sin_family=AF_INET,.sin_port=htons(port),
        .sin_addr.s_addr=htonl(INADDR_LOOPBACK)};
    int fd=socket(AF_INET,SOCK_DGRAM,0);
    if (fd<0) { perror("socket"); exit(1); }
    struct timeval limit={.tv_sec=2};
    if (server) {
        if (bind(fd,(struct sockaddr *)&addr,sizeof addr)) { perror("bind"); exit(1); }
        event("READY 127.0.0.1:%ld TEIDs=1001,1002",port);
    } else if (connect(fd,(struct sockaddr *)&addr,sizeof addr) ||
               setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&limit,sizeof limit)) {
        perror("UDP setup"); exit(1);
    }
    return fd;
}
