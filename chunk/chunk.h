#ifndef clox_chunk_h
#define clox_chunk_h


#include "../common.h"
#include "../value/value.h"
typedef enum{
    OP_CONSTANT,
    OP_RETURN,
}OpCode;

typedef struct{
    int count;
    int capacity;
    int* lines;
    // now code has nothing but it can store blocks consisting of bits with each block being byte
    uint8_t* code; 
    ValueArray constants;
}Chunk;

void initChunk(Chunk* chunk);
void freeChunk(Chunk* chunk);
void writeChunk(Chunk* chunk , uint8_t byte , int line);
int  addConstant(Chunk* chunk , Value value);
#endif