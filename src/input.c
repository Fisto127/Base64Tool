#include <stdio.h>
#include <stdlib.h>
#include "input.h"

char *read_line(void){
    size_t capacity = 16;
    size_t length = 0;
    int input;
    char *buffer = malloc(capacity * sizeof(char));
    if(buffer == NULL){
        printf("\tAllocation Failed\n");
        return NULL;
    }
    *buffer = '\0';
    size_t new_capacity = capacity;
    do {
        input = getchar();
        if (input != '\n' && input != EOF) {
             if (length+1 >= capacity){
                new_capacity = capacity*2;
                char *temp = realloc(buffer, (new_capacity)*sizeof(*buffer));
                if (temp == NULL){
                    free(buffer);
                    return NULL;
                } else {
                    capacity = new_capacity;
                    buffer = temp; 
                }
            }
            buffer[length]=(char)input; 
            length++;
        }
        
    } while (input != '\n' && input != EOF);
    buffer[length] = '\0';
    return buffer;
}