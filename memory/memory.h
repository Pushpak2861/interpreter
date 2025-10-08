#ifndef clox_memory_h
#define clox_memory_h

#define free_array(type , pointer , oldCount)\
    (type*)reallocate(pointer , oldCount , 0)

#define newgrow_array(type , pointer , oldcount ,newcount)\
    (type*)reallocate_new(pointer , oldcount , sizeof(type)*newcount)

#include "../common.h"

int growcapacity(int capacity);
void* reallocate(void* code ,int oldcapacity , int newcapacity );
void* reallocate_new(void* code , size_t oldcapacity , size_t newcapacity);

#endif

//what happens here is that when you call reallocate giving the void* converts
//to pointer type given in free array definition.