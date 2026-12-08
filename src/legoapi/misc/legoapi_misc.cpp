#include "decomp.h"
#include "legoapi/misc/utilities.h"
#include "nu2api/nucore/nustring.h"

void NuStrCatC(char *text, char character) {
    while (*text != '\0')
        text++;
    if (character != '\0') {
        *text = character;
        text[1] = '\0';
    }
}

char *IToX(char *output, i32 value) {
    char hex[] = "0123456789abcdef";
    i8 byte = value >> 24;
    output[0] = hex[(byte >> 4) & 15];
    output[1] = hex[byte & 15];
    byte = (value << 8) >> 24;
    output[2] = hex[(byte >> 4) & 15];
    output[3] = hex[byte & 15];
    byte = (value << 16) >> 24;
    output[4] = hex[(byte >> 4) & 15];
    output[5] = hex[byte & 15];
    byte = value;
    output[6] = hex[(byte >> 4) & 15];
    output[7] = hex[byte & 15];
    return output + 8;
}

void CatIToX(char *output, i32 value) {
    while (*output != '\0')
        ++output;
    *IToX(output, value) = '\0';
}

char *I64ToX(char *output, i64 value) {
    char hex[] = "0123456789abcdef";
    const i32 high = reinterpret_cast<const i32 *>(&value)[1];
    const i32 low = reinterpret_cast<const i32 *>(&value)[0];
    i8 byte;
    byte = high >> 24;
    output[0] = hex[(byte >> 4) & 15];
    output[1] = hex[byte & 15];
    byte = (high << 8) >> 24;
    output[2] = hex[(byte >> 4) & 15];
    output[3] = hex[byte & 15];
    byte = (high << 16) >> 24;
    output[4] = hex[(byte >> 4) & 15];
    output[5] = hex[byte & 15];
    byte = high;
    output[6] = hex[(byte >> 4) & 15];
    output[7] = hex[byte & 15];
    byte = low >> 24;
    output[8] = hex[(byte >> 4) & 15];
    output[9] = hex[byte & 15];
    byte = (low << 8) >> 24;
    output[10] = hex[(byte >> 4) & 15];
    output[11] = hex[byte & 15];
    byte = (low << 16) >> 24;
    output[12] = hex[(byte >> 4) & 15];
    output[13] = hex[byte & 15];
    byte = low;
    output[14] = hex[(byte >> 4) & 15];
    output[15] = hex[byte & 15];
    return output + 16;
}

void CatI64ToX(char *output, i64 value) {
    while (*output != '\0')
        ++output;
    *I64ToX(output, value) = '\0';
}

i32 IsTok(char const *text, char const *token) {
    return text[0] == token[0] && text[1] == token[1] && text[2] == token[2] && text[3] == token[3];
}
