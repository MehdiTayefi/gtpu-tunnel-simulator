#include "gtpu.h"
#include "lab.h"
#include <stdio.h>
#include <ctype.h>
#include <inttypes.h>
#include <unistd.h>
#include <errno.h>

int main(void) {
    Tunnel tunnels[]={{1001,0,0},{1002,0,0}};
    int fd=endpoint(1);
    for (;;) {
        struct sockaddr_in peer;
        socklen_t len=sizeof peer;
        uint8_t buf[MAX_PACKET+1];
        ssize_t n=recvfrom(fd,buf,sizeof buf,0,(struct sockaddr *)&peer,&len);
        if (n<0) {
            if (errno==EINTR) continue;
            perror("recvfrom");
            close(fd);
            return 1;
        }
        Message msg;
        if (n>MAX_PACKET || !decode(buf,(size_t)n,&msg)) {
            event("DROP invalid or unsupported packet");
            continue;
        }
        if (msg.type==ECHO_REQ) {
            msg.type=ECHO_RESP;
            size_t size=encode(buf,sizeof buf,&msg);
            if (!size || sendto(fd,buf,size,0,(struct sockaddr *)&peer,len)!=(ssize_t)size)
                perror("sendto");
            else event("Echo Response seq=%u",(unsigned)msg.seq);
            continue;
        }
        if (msg.type!=GPDU) { event("DROP unexpected response"); continue; }
        Tunnel *t=lookup(tunnels,sizeof tunnels/sizeof *tunnels,msg.teid);
        if (!t) { event("DROP unknown TEID=%" PRIu32,msg.teid); continue; }
        if (!valid_ip(msg.data,msg.size)) { event("DROP invalid inner IP"); continue; }
        t->packets++;
        t->bytes+=msg.size;
        char text[MAX_PACKET];
        for (size_t i=28;i<msg.size;i++)
            text[i-28]=isprint(msg.data[i]) ? (char)msg.data[i] : '.';
        text[msg.size-28]=0;
        event("G-PDU TEID=%" PRIu32 " packets=%zu bytes=%zu text=%s",
              t->id,t->packets,t->bytes,text);
    }
}
