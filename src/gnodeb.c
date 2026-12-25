#include "gtpu.h"
#include "lab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <inttypes.h>
#include <errno.h>

int main(int argc, char **argv) {
    uint8_t ip[MAX_PACKET-8],buf[MAX_PACKET+1];
    Message m={0};
    if (argc==2 && !strcmp(argv[1],"echo")) {
        m.type=ECHO_REQ;
        m.seq=(uint16_t)getpid();
    } else if (argc==4 && !strcmp(argv[1],"send")) {
        char *end;
        errno=0;
        unsigned long id=strtoul(argv[2],&end,10);
        if (errno || *end || !id || id>UINT32_MAX ||
            strspn(argv[2],"0123456789")!=strlen(argv[2])) {
            fprintf(stderr,"Invalid TEID\n"); return 2;
        }
        m.type=GPDU;
        m.teid=(uint32_t)id;
        m.data=ip;
        m.size=make_ip(ip,sizeof ip,argv[3]);
    } else {
        fprintf(stderr,"Usage: %s echo | send TEID \"text\"\n",argv[0]); return 2;
    }
    size_t n=encode(buf,MAX_PACKET,&m);
    if (!n) { fprintf(stderr,"Maximum text size is 1464 bytes\n"); return 2; }
    int fd=endpoint(0);
    if (send(fd,buf,n,0)!=(ssize_t)n) { perror("send"); close(fd); return 1; }
    if (m.type==GPDU) {
        event("Sent %zu bytes TEID=%" PRIu32 " (check UPF log)",n,m.teid);
    } else {
        Message response;
        ssize_t got=recv(fd,buf,sizeof buf,0);
        if (got<0 || !decode(buf,(size_t)got,&response) ||
            response.type!=ECHO_RESP || response.seq!=m.seq) {
            fprintf(stderr,"Echo failed or timed out. Is UPF running?\n");
            close(fd); return 1;
        }
        event("Echo OK seq=%u",(unsigned)m.seq);
    }
    close(fd);
    return 0;
}
