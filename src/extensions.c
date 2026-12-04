#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "extensions.h"

/* 
Known extensions 
    {extension [8], signatureBytes [8], signatureLength, offset}
*/
static const extension supportedExtensions[] = {
    {".png",     {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A}, 8, 0},
    {".jpg",     {0xFF, 0xD8, 0xFF},                               3, 0},
    {".gif",     {0x47, 0x49, 0x46, 0x38},                         4, 0},
    {".bmp",     {0x42, 0x4D},                                     2, 0},
    {".tiff",    {0x49, 0x49, 0x2A, 0x00},                         4, 0},
    {".ico",     {0x00, 0x00, 0x01, 0x00},                         4, 0},
    {".pdf",     {0x25, 0x50, 0x44, 0x46},                         4, 0},
    {".zip",     {0x50, 0x4B, 0x03, 0x04},                         4, 0},
    {".rar",     {0x52, 0x61, 0x72, 0x21, 0x1A, 0x07, 0x00},       7, 0},
    {".7z",      {0x37, 0x7A, 0xBC, 0xAF, 0x27, 0x1C},             6, 0},
    {".gz",      {0x1F, 0x8B},                                     2, 0},
    {".bz2",     {0x42, 0x5A, 0x68},                               3, 0},
    {".xz",      {0xFD, 0x37, 0x7A, 0x58, 0x5A, 0x00},             6, 0},
    {".flac",    {0x66, 0x4C, 0x61, 0x43},                         4, 0},
    {".ogg",     {0x4F, 0x67, 0x67, 0x53},                         4, 0},
    {".mkv",     {0x1A, 0x45, 0xDF, 0xA3},                         4, 0},
    {".exe",     {0x4D, 0x5A},                                     2, 0},
    {".elf",     {0x7F, 0x45, 0x4C, 0x46},                         4, 0},
    {".class",   {0xCA, 0xFE, 0xBA, 0xBE},                         4, 0},
    {".sqlite",  {0x53, 0x51, 0x4C, 0x69, 0x74, 0x65, 0x20, 0x66, 0x6F, 0x72, 0x6D, 0x61, 0x74, 0x20, 0x33, 0x00},                                    16, 0}
};

const size_t extensionEntries = sizeof(supportedExtensions) / sizeof(supportedExtensions[0]);

const char *detect_file_type(const unsigned char *data, size_t size){
    if(data == NULL){
        return NULL;
    }
    for (size_t i = 0; i < extensionEntries; i++) {
        if (size < supportedExtensions[i].offset + supportedExtensions[i].signatureLength) {
            continue;
        }
        const unsigned char *signatureLookup = data + supportedExtensions[i].offset;
        if (memcmp(signatureLookup, supportedExtensions[i].signatureBytes, supportedExtensions[i].signatureLength) == 0){
            return supportedExtensions[i].extension;
        }
    }
    return NULL;
}