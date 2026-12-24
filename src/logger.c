#include "lab.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
void event(const char *fmt,...) {
    char stamp[32];
    time_t now=time(NULL);
    strftime(
        stamp,
        sizeof stamp,
        "%F %T",
        localtime(&now)
    );
    printf("[%s] ",stamp);
    va_list ap;
    va_start(ap,fmt);
    vprintf(fmt,ap);
    va_end(ap);
    putchar('\n');
    fflush(stdout);
}
