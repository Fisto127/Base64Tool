#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include "base64.h"

static const char base64_table [] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char hex_table [] = "0123456789ABCDEF";

/* Helper Functions */
static bool isBase64Valid(const unsigned char *in, size_t i) {
    //possible ABCD / ABC= / AB==
    //not possible =BCD / A=CD / AB=D 
    return !((in[i] == '=')||(in[i+1] == '=')||((in[i+2] == '=')&&(in[i+3] != '=')));
}

static int b64_to_val(char c) {
    if (c == '=') return 0;
    for (int i = 0; i < 64; i++) {
        if (base64_table[i] == c) {
            return i;
        }
    }
    return -1;
}

static int hex_to_val(char c){
    const char *ptr = strchr(hex_table, toupper(c));
    if(ptr !=NULL){
        return ptr - hex_table;
    } else {
        return -1;
    }
}

/* Encoder & Decoders */
size_t encode_block(const unsigned char *in, size_t len, char *out){
    size_t j=0, i=0;
    unsigned int var = 0;
    unsigned int extract[4];
    for(; i+3 <= len; i+=3){
        var = 0;
        //write 3 bytes in single 24bits
        var |=(in[i]<<16)|(in[i+1]<<8)|(in[i+2]<<0);
        //write 24bits into 4x6bit
        extract[0] = (var >> 18) & 0x3F;
        extract[1] = (var >> 12) & 0x3F;
        extract[2] = (var >> 6) & 0x3F;
        extract[3] = var & 0x3F;
        //extract 4x6bits into string
        out[j++] = base64_table[extract[0]];
        out[j++] = base64_table[extract[1]];
        out[j++] = base64_table[extract[2]];
        out[j++] = base64_table[extract[3]];
    }
    size_t remaining = len - i;
    switch (remaining)
    {
        case 1:
            var = in[i]<<16;
            extract[0] = (var >> 18) & 0x3F;
            extract[1] = (var >> 12) & 0x3F;
            out[j++] = base64_table[extract[0]];
            out[j++] = base64_table[extract[1]];
            out[j++] = '=';
            out[j++] = '=';
            break;
        
        case 2:
            var = (in[i]<<16)|(in[i+1]<<8);
            extract[0] = (var >> 18) & 0x3F;
            extract[1] = (var >> 12) & 0x3F;
            extract[2] = (var >> 6) & 0x3F;
            out[j++] = base64_table[extract[0]];
            out[j++] = base64_table[extract[1]];
            out[j++] = base64_table[extract[2]];
            out[j++] = '=';
            break;
    }
    out[j]='\0';
    return j;
}

size_t decode_block(const unsigned char *in, size_t len, char *out){
    if (len % 4 !=0){
        //corrupt input must be multiple of 4 with padding
        return (size_t)-1;
    }
    //check
    size_t i = 0, j = 0;;
    int extract [4]; 
    unsigned int var;
    bool isPadded = 0;
    for (; i < len; i += 4){
        if (isPadded){
            //Padding in the middle
            return (size_t)-1;
        } else if (!isBase64Valid(in, i)){
            //invalid input
            return (size_t)-1;
        }
        extract [0] = b64_to_val(in[i]);
        extract [1] = b64_to_val(in[i+1]);
        extract [2] = b64_to_val(in[i+2]);
        extract [3] = b64_to_val(in[i+3]);
        //check for corrupt values
        if (in[i+2] == '=' && (extract[1] & 0x0F) != 0) {
            return (size_t)-1;
        }
        if (in[i+3] == '=' && in[i+2] != '=' && (extract[2] & 0x03) != 0) {
            return (size_t)-1;
        }
        if ((extract[0]<0) || (extract[1]<0) || (extract[2]<0) || (extract[3]<0)){
            return (size_t)-1;
        } 
        var = (extract[0]<<18) | (extract[1]<<12) | (extract[2]<<6) | extract[3];
        if ((in[i+2] == '=') && (in[i+3] == '=')) {
            out[j++] = (var >> 16) & 0xFF;
            isPadded = 1;
        } else if (in[i+3] == '=') {
            out[j++] = (var >> 16) & 0xFF;
            out[j++] = (var >> 8) & 0xFF;
            isPadded = 1;
        } else {
            out[j++] = (var >> 16) & 0xFF;
            out[j++] = (var >> 8) & 0xFF;
            out[j++] = var & 0xFF;
        }
    }
    return j;
}

size_t hexToBytes(const char *input, unsigned char *output){
    size_t i=0, j=0;
    int high = 0, low = 0, expectingHigh = 1;
    while (input[i] != '\0'){
        if (input[i] == ' '){
            i++;
            continue;
        }
        int value = hex_to_val(input[i]);
        if(value == -1){
            return (size_t)-1;
        } 
        if (expectingHigh){
            high = value;
            expectingHigh=0;
        } else {
            low = value;
            output[j] = (high << 4) | low;
            j++;
            expectingHigh=1;
        } 
        i++;
    }
    if(!expectingHigh){
        return (size_t)-1;
    }
    return j;
}

/* Callback */
size_t encode_callback(const char *in, size_t len, char *out){
    encode_block((const unsigned char *)in, len, out);
    return strlen(out);
}

size_t decode_callback(const char *in, size_t len, char *out){
    return decode_block((const unsigned char *)in, len, out);
}

size_t hex_encode_callback(const char *in, size_t len, char *out){
    unsigned char *result = malloc((len/2)+1);
    if (result == NULL){
        return (size_t)-1;
    }
    size_t real_len = hexToBytes(in, result);
    if (real_len == (size_t)-1) {
        free(result);
        return (size_t)-1;
    }
    size_t len_out = encode_block(result, real_len, out);
    free(result);
    return len_out;
}