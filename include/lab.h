#ifndef LAB_H
#define LAB_H
#include <netinet/in.h>
#include <stdint.h>
#include <stddef.h>
int endpoint(int server);
void event(const char *fmt,...);
typedef struct { uint32_t id; size_t packets, bytes; } Tunnel;
Tunnel *lookup(Tunnel *table, size_t count, uint32_t id);
#endif
