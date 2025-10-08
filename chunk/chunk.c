#include <stdlib.h>
#include "chunk.h"
#include "../memory/memory.h"

void initChunk(Chunk* chunk){
    chunk->count = 0;
    chunk->capacity = 0;
    chunk->code = NULL;
    chunk->lines = NULL;
    initValueArray(&chunk->constants);
}

void freeChunk(Chunk* chunk){
    free_array(uint8_t , chunk->code , chunk->capacity);
    free_array(int,chunk->lines,chunk->capacity);
    freeValueArray(&chunk->constants);
    initChunk(chunk);
}

void writeChunk(Chunk* chunk , uint8_t byte , int line){
    if (chunk->capacity< chunk->count+1){
        int oldCapacity = chunk->capacity;
        chunk->capacity = growcapacity(oldCapacity);
        chunk->code = reallocate(chunk->code , oldCapacity ,chunk->capacity);
        chunk->lines = newgrow_array(int,chunk->lines , oldCapacity , chunk->capacity);
    }
    chunk->lines[chunk->count] = line;
    chunk->code[chunk->count] = byte;
    chunk->count++;
}

int addConstant(Chunk* chunk , Value value){
    writeValueArray(&chunk->constants , value);
    return chunk->constants.count - 1;
}
