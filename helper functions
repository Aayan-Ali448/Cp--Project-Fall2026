#include "cipher_tool.h"

void toUpperCopy(const char* source, char* destination, int size) {
    const char* srcPtr = source;
    char* dstPtr = destination;
    int count = 0;

    while (*srcPtr != '\0' && count < size - 1) {
        *dstPtr = (char)toupper((unsigned char)*srcPtr);
        srcPtr++;
        dstPtr++;
        count++;
    }
    *dstPtr = '\0';
}

int alphabetIndex(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a';
    return -1;
}

int mod26(int value) {
    int result = value % 26;
    if (result < 0) result += 26;
    return result;
}
