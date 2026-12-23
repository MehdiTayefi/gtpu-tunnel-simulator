#include "gtpu.h"
#include <string.h>

static void put16(uint8_t *p, uint16_t x) {
    p[0]=x>>8;
    p[1]=x&255;
}
static uint16_t get16(const uint8_t *p) {
    return (uint16_t)((p[0]<<8)|p[1]);
}

size_t encode(uint8_t *out, size_t cap, const Message *m) {
    if (!out || !m || cap<8) return 0;
    if (m->type==GPDU) {
        if (!m->teid || !m->data || !m->size ||
            m->size>UINT16_MAX || m->size>cap-8) return 0;
        out[0]=0x30;
        out[1]=GPDU;
        put16(out+2,m->size);
        put16(out+4,m->teid>>16);
        put16(out+6,m->teid&65535);
        memcpy(out+8,m->data,m->size);
        return 8+m->size;
    }
    if ((m->type!=ECHO_REQ && m->type!=ECHO_RESP) || m->teid || m->size) return 0;
    size_t n=m->type==ECHO_REQ ? 12 : 14;
    if (cap<n) return 0;
    memset(out,0,n);
    out[0]=0x32; 
    out[1]=m->type;
    put16(out+2,n-8);
    put16(out+8,m->seq);
    if (n==14) out[12]=14;
    return n;
}

int decode(const uint8_t *b, size_t n, Message *m) {
    if (!b || !m || n<8 || get16(b+2)!=n-8) return 0;
    uint32_t id=((uint32_t)get16(b+4)<<16)|get16(b+6);
    if (b[0]==0x30 && b[1]==GPDU && id && n>8) {
        *m=(Message){GPDU,id,0,b+8,n-8};
        return 1;
    }
    if (b[0]!=0x32 || id || n<12 || b[10] || b[11]) return 0;
    if ((b[1]==ECHO_REQ && n==12) ||
        (b[1]==ECHO_RESP && n==14 && b[12]==14)) {
        *m=(Message){.type=b[1],.seq=get16(b+8)};
        return 1;
    }
    return 0;
}

static uint16_t checksum(const uint8_t *p) {
    uint32_t sum=0;
    for (int i=0;i<20;i+=2) sum+=get16(p+i);
    while (sum>>16) sum=(sum&65535)+(sum>>16);
    return (uint16_t)~sum;
}
size_t make_ip(uint8_t *out, size_t cap, const char *text) {
    if (!out || !text || cap<28) return 0;
    size_t len=strlen(text);
    if (len>cap-28 || len>65535-28) return 0;
    uint8_t header[28]={
        0x45,0,0,0,0,1,0x40,0,64,17,0,0,
        10,0,0,1,10,0,0,2,0xc0,1,0xc0,2,0,0,0,0
    };
    put16(header+2,28+len);
    put16(header+10,checksum(header));
    put16(header+24,8+len);
    memcpy(out,header,28);
    memcpy(out+28,text,len);
    return 28+len;
}
int valid_ip(const uint8_t *p, size_t n) {
    return p && n>=28 && p[0]==0x45 && get16(p+2)==n &&
           !(get16(p+6)&0xbfff) && p[9]==17 && !checksum(p) &&
           get16(p+24)==n-20 && get16(p+26)==0;
}
