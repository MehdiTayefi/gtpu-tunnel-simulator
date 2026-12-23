#ifndef GTPU_H
#define GTPU_H
#include <stddef.h>
#include <stdint.h>
enum { ECHO_REQ=1, ECHO_RESP=2, GPDU=255, MAX_PACKET=1500 };

typedef struct {
    uint8_t type;
    uint32_t teid;
    uint16_t seq;
    const uint8_t *data;
    size_t size;
} Message;
size_t encode(uint8_t *out, size_t capacity, const Message *m);
int decode(const uint8_t *buf, size_t n, Message *m);
size_t make_ip(uint8_t *out, size_t capacity, const char *text);
int valid_ip(const uint8_t *p, size_t n);
#endif
