#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "base64.h"
#include "file.h"
#include "extensions.h"

/* File encoding and decoding */
int get_file_info(const char *path, FileInfo *info){
    if (path == NULL || info == NULL) {
        return -1;
    }
    FILE *file = fopen(path, "rb");
    if (file == NULL){
        printf("\tCouldnt open file\n");
        return -1;
    }
    int seek_status = fseek(file, 0, SEEK_END);
    if (seek_status != 0){
        printf("\tError while reading file\n");
        fclose(file);
        return -1;
    }
    /* File size */
    long size = ftell(file);
    if (size == -1L) {
        printf("\tError while retrieving the file\n");
        fclose(file);
        return -1;
    }
    info->size = size;
    /* File name and extension */
    const char *nameWin = strrchr(path, '\\');
    const char *nameLin = strrchr(path, '/');
    const char *separator;
    if (nameWin == NULL) {
        separator = nameLin;
    } else if (nameLin == NULL) {
        separator = nameWin;
    } else {
        separator = (nameWin > nameLin) ? nameWin : nameLin;
    }
    const char *filename;
    if (separator != NULL) {
        filename = separator + 1;
    } else {
        filename = path;
    }
    const char *dot = strrchr(filename, '.');
    size_t name_length;
    if (*filename == '\0') {
        printf("\tInvalid filename\n");
        fclose(file);
        return -1;
    }
    if (dot != NULL && dot != filename) {
        name_length = (size_t)(dot - filename);
    } else {
        name_length = strlen(filename);
        dot = NULL;
    }
    if (name_length>= sizeof(info->name)) {
        printf("\tFilename is too long\n");
        fclose(file);
        return -1;
    }  
    memcpy(info->name, filename, name_length);
    info->name[name_length] = '\0';
    if (dot != NULL && dot[1]!='\0'){
        size_t extension_length = strlen(dot + 1);
        if (extension_length >= sizeof(info->extension)) {
            printf("\tExtension is too long\n");
            fclose(file);
            return -1;
        }
        strcpy(info->extension, dot + 1);
    } else {
        info->extension[0] = '\0';        
    }
    fclose(file);
    return 0;
}

int encode_file(const char *path){
    if (path == NULL) {
        printf("\tUnvalid path\n");
        return -1;
    }
    FileInfo file;
    int fileInfoRestult = get_file_info(path, &file);
    if (fileInfoRestult == -1){
        printf("\tError while retrieving file informations\n");
        return -1;
    }
    if (file.size < 0) {
        printf("\tUnvalid file size\n");
        return -1;
    }
    size_t inputSize = (size_t)file.size;
    unsigned char *buffer = malloc(inputSize > 0 ? inputSize : 1);
    if(buffer == NULL){
        printf("\tCouldnt Allocate input memory\n");
        return -1;
    }
    FILE *input = fopen(path, "rb");
    if (input == NULL) {
        printf("\tCouldn't open input file\n");
        free(buffer);
        return -1;
    }
    size_t bytesRead = fread(buffer, 1, (size_t)file.size, input);
    if (bytesRead != (size_t)file.size){
        printf("\tSize mismatch\n");
        fclose(input);
        free(buffer);
        return -1;
    }
    if (fclose(input) != 0) {
        printf("\tError closing input file\n");
        free(buffer);
        return -1;
    }
    size_t groups = inputSize / 3 + (inputSize % 3 != 0);
    if (groups > (SIZE_MAX - 1) / 4) {
        printf("\tFile is too large\n");
        free(buffer);
        return -1;
    }
    size_t outputSize = groups * 4 + 1;
    char *output = malloc((size_t)outputSize);
    if(output == NULL){
        printf("\tCouldn't allocate output momory\n");
        free(buffer);
        return -1;
    }
    size_t encoded_length = encode_block(buffer, (size_t)file.size, output);
    size_t pathLength = strlen(path);
    char *outputPath = malloc(pathLength + sizeof(".base64"));
    if(outputPath == NULL){
        printf("\tCouldnt allocate memory for file name\n");
        free(buffer);
        free(output);
        return -1;
    }
    strcpy(outputPath, path);
    strcat(outputPath, ".base64");
    FILE *outputFile = fopen(outputPath, "wb");
    if (outputFile == NULL){
        printf("\tCouldn't open create output file\n");
        free(buffer);
        free(output);
        free(outputPath);
        return -1;
    }
    size_t bytesWritten = fwrite(output, 1, encoded_length, outputFile);
    if (bytesWritten != encoded_length) {
        printf("\tCouldn't finish writing output file\n");
        fclose(outputFile);
        remove(outputPath);
        free(buffer);
        free(output);
        free(outputPath);
        return -1;
    }
    if (fclose(outputFile) != 0) {
        printf("\tError while closing output file\n");
        remove(outputPath);
        free(buffer);
        free(output);
        free(outputPath);
        return -1;
    }
    free(buffer);
    free(output);
    free(outputPath);
    return 0;
}

int decode_file(const char *path){
    if (path == NULL) {
        printf("\tUnvalid path\n");
        return -1;
    }
    FileInfo file;
    int fileInfoRestult = get_file_info(path, &file);
    if (fileInfoRestult == -1){
        printf("\tError while retrieving file informations\n");
        return -1;
    }
    if (file.size < 0) {
        printf("\tUnvalid file size\n");
        return -1;
    }
    size_t inputSize = (size_t)file.size;
    unsigned char *buffer = malloc(inputSize > 0 ? inputSize : 1);
    if(buffer == NULL){
        printf("\tCouldnt Allocate input memory\n");
        return -1;
    }
    FILE *input = fopen(path, "rb");
    if (input == NULL) {
        printf("\tCouldn't open input file\n");
        free(buffer);
        return -1;
    }
    size_t bytesRead = fread(buffer, 1, (size_t)file.size, input);
    if (bytesRead != (size_t)file.size){
        printf("\tSize mismatch\n");
        fclose(input);
        free(buffer);
        return -1;
    }
    if (fclose(input) != 0) {
        printf("\tError closing input file\n");
        free(buffer);
        return -1;
    }
    size_t cleanSize = 0;
    for (size_t i = 0; i < bytesRead; i++) {
        if (buffer[i] == ' '  || buffer[i] == '\t' || buffer[i] == '\n' || buffer[i] == '\r') {
            continue;
        }
        buffer[cleanSize++] = buffer[i];
    }
    inputSize = cleanSize;
    if (inputSize % 4 != 0) {
        printf("\tInvalid Base64 length\n");
        free(buffer);
        return -1;
    }
    size_t groups = inputSize / 4;
    if (groups > SIZE_MAX / 3){
        printf("\tFile is too large\n");
        free(buffer);
        return -1;
    } 
    size_t outputSize = groups * 3;
    if(inputSize > 0 && buffer[inputSize-1] == '='){
        outputSize--;
        if (inputSize >= 2 && buffer[inputSize-2] == '='){
            outputSize--;
        }
    } 
    char *output = malloc(outputSize > 0? outputSize : 1);
    if(output == NULL){
        printf("\tCouldn't allocate output momory\n");
        free(buffer);
        return -1;
    }
    size_t decodedSize = decode_block(buffer, inputSize, output);
    if (decodedSize == (size_t)-1){
        free(buffer);
        free(output);
        return -1;
    }  
    const char *fileExtension = detect_file_type((const unsigned char *)output, decodedSize);
    if (fileExtension == NULL) {
        printf("\tPlease specify file extension (example: .html): ");
        char specifiedExtension[16];
        if (fgets(specifiedExtension, sizeof(specifiedExtension), stdin) == NULL) {
            free(buffer);
            free(output);
            return -1;
        }
        specifiedExtension[strcspn(specifiedExtension, "\n")] = '\0';
        if (specifiedExtension[0] == '\0') {
            free(buffer);
            free(output);
            return -1;
        }
        fileExtension = specifiedExtension;
    }
    char *outputPath = malloc(strlen(path)+strlen(fileExtension)+1);
    if (outputPath == NULL){
        printf("\tCouldn't allcoate output path memory\n");
        free(buffer);
        free(output);
        return -1;
    }
    strcpy(outputPath, path);
    strcat(outputPath, fileExtension);
    FILE *outputFile = fopen(outputPath, "wb");
    if (outputFile == NULL) {
        printf("\tCouldn't open output file\n");
        free(buffer);
        free(output);
        free(outputPath);
        return -1;
    }
    size_t bytesWritten = fwrite(output, 1, decodedSize, outputFile);
    if (bytesWritten != decodedSize) {
        printf("\tCouldn't finish writing output file\n");
        fclose(outputFile);
        remove(outputPath);
        free(buffer);
        free(output);
        free(outputPath);
        return -1;
    }
    if (fclose(outputFile) != 0) {
        printf("\tError while closing output file\n");
        remove(outputPath);
        free(outputPath);
        free(buffer);
        free(output);
        return -1;
    }
    free(outputPath);
    free(buffer);
    free(output);
    return 0;
}

