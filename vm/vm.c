#include "vm.h"
#include "../debug/debug.h"
#include "../common.h"

VM vm;

void initVM(){}

static InterpretResult run(){
    #define READ_BYTE() (*vm.ip++) //vm.ip holds the address *vm.ip gets the address similar to vm.ip[0] but once returned the value
    //inorder to increment the chunk.code existing inside vm.ip we use *vm.ip++
    #define READ_CONSTANT() (vm.chunk->constants.value[READ_BYTE()])

    for(;;){
        #ifdef DEBUG_TRACE_EXECUTION

            disassembleInstruction(vm.chunk , (int)(vm.ip - vm.chunk->code));
        
            #endif
        
        uint8_t instruction;
        switch(instruction = READ_BYTE()){
            case(OP_CONSTANT):{
                Value constant = READ_CONSTANT();
                printValue(constant);
                printf("\n");
                break;
            }
            case(OP_RETURN):{
                return INTERPRET_OK;
            }
        }
    }
    #undef READ_CONSTANT
    #undef READ_BYTE
    
}


InterpretResult interpret(Chunk* chunk){
    vm.chunk = chunk;
    //ip -> Instruction Pointer or Program Counter
    vm.ip = vm.chunk->code; //just for clarity and internal usage we use vm.chunk->code even chunk->code is good
    return run();
}

void freeVM(){}