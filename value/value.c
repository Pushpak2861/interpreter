#include <stdio.h>
#include <stdlib.h>
#include "value.h"
#include "../memory/memory.h"


void* growArray(Value* value ,int oldcapacity , int newcapacity){
    if(newcapacity==0){
        free(value);
        return NULL;
    }

    void* result = (Value*)realloc(value , sizeof(Value)*newcapacity);
    if(result==NULL){
        printf("memory realloc/malloc failed and exit status 1");
        exit(1);
    }
    return result;   
}

void initValueArray(ValueArray* array){
    array->capacity = 0;
    array->count = 0;
    array->value = NULL;
}

void writeValueArray(ValueArray* array , Value value){
    if(array->capacity<array->count+1){
        int oldcapacity = array->capacity;
        array->capacity = growcapacity(oldcapacity);
        array->value = growArray(array->value , oldcapacity , array->capacity);
    }
    array->value[array->count] = value;
    array->count++;
}

void freeValueArray(ValueArray* array){
    growArray(array->value ,array->capacity , 0 );
    initValueArray(array);
}

void printValue(Value value){
    printf("%4g" , value);
}