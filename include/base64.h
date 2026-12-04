#ifndef BASE64_H
#define BASE64_H

size_t encode_block(const unsigned char *in, size_t len, char *out);

size_t decode_block(const unsigned char *in, size_t len, char *out);

size_t hexToBytes(const char *input, unsigned char *output);

size_t encode_callback(const char *in, size_t len, char *out);

size_t decode_callback(const char *in, size_t len, char *out);

size_t hex_encode_callback(const char *in, size_t len, char *out);

typedef size_t(*b64)(const char *in, size_t len, char *out);

#endif