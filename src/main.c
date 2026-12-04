#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include <stdint.h>
#include <ctype.h>
#include "base64.h"
#include "input.h"
#include "file.h"

void processProcess(const char *prompt, b64 callback, const char *result, char choice){
    printf("\t%s : \n\t", prompt);
    char *input = read_line();
    size_t output_size;
    if (input == NULL) {
        printf("\tAllocation Failed!\n");
        return;
    }
    size_t len = strlen(input);
    if (len == 0){
        printf("\tNo input!\n");
        printf("============================================================\n");
        free(input);
        return;
    }
    size_t groups = len / 3 + (len % 3 != 0);
    if (groups > (SIZE_MAX - 1)/4) {
        free(input);
        printf("\tOverflow!\n");
        printf("============================================================\n");
        return;
    }
    if (choice == '1' || choice == '3'){
        output_size = (4*(len+2)/3)+1;
    } else {
        output_size = len;
    }
    char *output = malloc(output_size);
    if (output == NULL){
        printf("\tMemory Allocaiton Failed\n");
        free(input);
        return;
    }
    size_t out_len = callback(input, len, output);
    printf("\t\tV    V    V    V    V    V    V\n");
    if (out_len == (size_t)-1) {
        printf("\tInvalid format!\n");
        printf("============================================================\n");
    } else if (choice == '4') {
        printf("\t%s : ", result);
        for (size_t i = 0; i < out_len; i++) {
            printf("%02X ", (unsigned char)output[i]);
        }
        printf("\n");
    } else {
        output[out_len] ='\0';
        printf("\t%s : %s\n", result, output);
        printf("============================================================\n");
    }
    free(input);
    free(output);
}

void processFile(const char *prompt, file_operation callback){
    printf("\t%s :\n\t", prompt);
    char *path = read_line();
    if (path == NULL) {
        printf("\tAllocation Failed\n");
        return;
    }
    FileInfo file;
    int fileInfoResult = get_file_info(path, &file);
    if (fileInfoResult == -1){
        printf("\tOperation Failed\n");
        free(path);
        return;
    }
    printf("============================================================\n");
    printf("\tFile info\n");
    printf("\tName : %s\n", file.name);
    printf("\tExtension : %s\n", file.extension);
    printf("\tSize : %ld Bytes\n", file.size);
    printf("============================================================\n");
    printf("\tProceed ? (Y/N)\n");
    char confirmation = _getch();
    if (toupper((unsigned char)confirmation) != 'Y'){
        printf("\tExiting ...");
        free(path);
        return;
    }
    if (callback == NULL) {
        printf("\tInvalid file operation\n");
        free(path);
        return;
    }
    int encode_status = callback(path);
    if (encode_status == -1){
        printf("============================================================\n");
        printf("\tOpeeration failed!\n");
        printf("============================================================\n");
    } else {
        printf("============================================================\n");
        printf("\tOperation completed!\n");
        printf("============================================================\n");
    }
    free(path);
    return;
}

void displayMenu(void){
    printf("============================================================\n");
    printf("====================== BASE64 TOOL =========================\n");
    printf("============================================================\n");
    printf("=====    1. Encode Text to Base64                      =====\n");
    printf("=====    2. Decode Base64 to Text                      =====\n");
    printf("=====    3. Eecode Hex to Base64                       =====\n");
    printf("=====    4. Decode Base64 to Hex                       =====\n");
    printf("=====    5. Encode File to Base64                      =====\n");
    printf("=====    6. Decode Base64 file to Original file        =====\n");
    printf("=====    7. Exit                                       =====\n");
    printf("============================================================\n");
    printf("============================================================\n");
}

int main(void) {
    char choice;
    system("mode con: cols=60 lines=40");
    do {
        system("cls");
        displayMenu();
        choice = _getch();
        switch(choice){
            case '1':
                processProcess("Enter Text", encode_callback, "Base64", choice);
                break;
            case '2':
                processProcess("Enter Base64", decode_callback, "Text", choice);
                break;
            case '3':
                processProcess("Enter Bytes", hex_encode_callback, "Base64", choice);
                break;
            case '4':
                processProcess("Enter Base64", decode_callback, "Hex", choice);
                break;
            case '5':
                processFile("Enter File path", encode_file);
                break;
            case '6':
                processFile("Enter File path", decode_file);
                break;
            case '7':
                printf("\nExiting...\n");
                break;
            default:
                printf("\tChoose to proceed.\n");
                printf("============================================================\n");
                break;
        }
        if (choice != '7') {
            printf("\tPress any key...\n");
            _getch();
        }
    } while (choice !='7');
}