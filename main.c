#include "common.h"
#include "chunk/chunk.h"
#include "debug/debug.h"
#include "vm/vm.h"


int main(int argc , char *argv[]){

    initVM();

    Chunk chunk;
    initChunk(&chunk);

    int constant = addConstant(&chunk , 1.2);

    printf("completed intializing chunk \n");
    writeChunk(&chunk , OP_CONSTANT , 123);
    writeChunk(&chunk , constant , 123);
    writeChunk(&chunk , OP_RETURN , 123);
    printf("completed writing chunk \n");

    disassembleChunk(&chunk , "test chunk");
    interpret(&chunk);
    freeVM();
    freeChunk(&chunk);
    printf("freed chunk \n");
    
    return 0;
}