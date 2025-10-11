#ifndef clox_vm_h
#define clox_vm_h

#include "../common.h"
#include "../chunk/chunk.h"

typedef struct {
    Chunk* chunk;
    uint8_t* ip;
}VM;

typedef enum{
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
}InterpretResult;

extern VM vm;

void initVM();
InterpretResult interpret(Chunk* chunk);
void freeVM();

#endif
