#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>
#include <time.h>
#define randnum(min, max) \
    ((rand() % (int)(((max) + 1) - (min))) + (min))
#endif