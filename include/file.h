#ifndef FILE_H
#define FILE_H

typedef struct {
    char name[256];
    char extension[16];
    long size;
} FileInfo;

int get_file_info(const char *path, FileInfo *info);

int encode_file(const char *path);

int decode_file(const char *path);

typedef int (*file_operation)(const char *path);

#endif