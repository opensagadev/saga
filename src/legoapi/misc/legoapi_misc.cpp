#include "decomp.h"
#include "legoapi/misc/utilities.h"

void CatIToX(char *output, i32 value) {
    while (*output != '\0')
        ++output;
    *IToX(output, value) = '\0';
}

void CatI64ToX(char *output, i64 value) {
    while (*output != '\0')
        ++output;
    *I64ToX(output, value) = '\0';
}

