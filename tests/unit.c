#include "gtpu.h"
#include "lab.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    uint8_t b[64],ip[64];
    Message m={.type=GPDU,.teid=0x81234567,.data=(const uint8_t *)"abc",.size=3},r;
    uint8_t ref[]={0x30,255,0,3,0x81,0x23,0x45,0x67,97,98,99};
    assert(!encode(b,10,&m));
    assert(encode(b,11,&m)==11 && !memcmp(b,ref,11));
    assert(decode(b,11,&r) && r.teid==m.teid && !memcmp(r.data,"abc",3));
    for (size_t i=0;i<11;i++) assert(!decode(b,i,&r));
    b[0]=0x34;
    assert(!decode(b,11,&r));
    b[0]=0x30;
    memset(b+4,0,4);
    assert(!decode(b,11,&r));
    m=(Message){.type=ECHO_REQ,.seq=0xabcd};
    uint8_t request[]={0x32,1,0,4,0,0,0,0,0xab,0xcd,0,0};
    assert(encode(b,12,&m)==12 && !memcmp(b,request,12));
    assert(decode(b,12,&r) && r.seq==m.seq);
    m.type=ECHO_RESP;
    assert(encode(b,14,&m)==14 && b[12]==14 && !b[13] && decode(b,14,&r));
    b[12]=0;
    assert(!decode(b,14,&r));
    assert(!make_ip(ip,28,"a"));
    assert(make_ip(ip,64,"test")==32 && valid_ip(ip,32));
    ip[8]++;
    assert(!valid_ip(ip,32));
    Tunnel table[]={{1001,0,0},{1002,0,0}};
    assert(lookup(table,2,1002)==table+1 && !lookup(table,2,9999));
    puts("Unit tests PASS");
}
