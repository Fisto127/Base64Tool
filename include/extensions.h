#ifndef EXTENSIONS_h
#define EXTENSIONS_h

#include <stddef.h>

typedef struct {
    char extension [8]; //".png" ".pdf" ".mp3" etc...
    unsigned char signatureBytes [32]; // file signature
    unsigned int signatureLength;
    unsigned int offset; // offset of signature
} extension;

const char *detect_file_type(const unsigned char *data, size_t size);

#endif
