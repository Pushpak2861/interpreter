#include <stdlib.h>
#include "chunk.h"
#include "../memory/memory.h"

void initChunk(Chunk* chunk){
    chunk->count = 0;
    chunk->capacity = 0;
    chunk->code = NULL;
    chunk->lines = NULL;
    chunk->lineCapacity =0;
    chunk->lineRuns = NULL;
    chunk->lineCount =0;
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
    }
    chunk->code[chunk->count] = byte;
    chunk->count++;

    if(chunk->lineCount>0 && chunk->lines[chunk->lineCount-1] == line){
        chunk->lineRuns[chunk->lineCount-1]++;
    }else{
        if(chunk->lineCapacity<chunk->lineCount+1){
            int oldcap = chunk->lineCapacity;
            chunk->lineCapacity = growcapacity(oldcap);
            chunk->lines = newgrow_array(int , chunk->lines , oldcap , chunk->lineCapacity);
            chunk->lineRuns = newgrow_array(int , chunk->lineRuns , oldcap , chunk->lineCapacity);
        }
        chunk->lines[chunk->lineCount] = line;
        chunk->lineRuns[chunk->lineCount] = 1;
        chunk->lineCount++;
    }
}

int addConstant(Chunk* chunk , Value value){
    writeValueArray(&chunk->constants , value);
    return chunk->constants.count - 1;
}
