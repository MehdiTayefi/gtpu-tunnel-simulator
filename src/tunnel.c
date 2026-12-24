#include "lab.h"
Tunnel *lookup(Tunnel *table, size_t count, uint32_t id) {
    for (size_t i=0;i<count;i++)
        if (table[i].id==id && id) return &table[i];
    return NULL;
}
