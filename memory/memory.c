
#include <stdlib.h>
#include "memory.h"

int growcapacity(int capacity){
    if (capacity < 8){
        return 8;
    }
    else{
        return (capacity*2);
    }
}

//Why cast (uint8_t*) realloc returns void* (a “typeless pointer”).
// This doesn’t change the memory. It just tells the compiler: “treat this generic block of memory as if it’s an array of uint8_t.”But your struct expects uint8_t* code.

void* reallocate(void* code , int oldcapacity , int newcapacity){
    if(newcapacity == 0){
        free(code);
        return NULL;
    }
//so void* is like it can accept any type but can't modify it if you want to modify you need to assign it to specific type and modify it further specific type 
//here is chunk->code which is type of uint_8t* so if you assign this result variable to code then you can modify
    void* result = realloc(code , sizeof(uint8_t)*newcapacity); 
    if (result == NULL) {
        printf("memory realloc/malloc failed and exit status 1");
        exit(1);
    }    
    return result;
}


void* reallocate_new(void* code , size_t oldcapacity , size_t newcapacity){
    if(newcapacity == 0){
        free(code);
        return NULL;
    }

    void* result = realloc(code , newcapacity);
    if(result==NULL){
        printf("memory realloc/malloc failed and exit status 1");
        exit(1);
    }
    return result;
}

