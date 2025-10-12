#include "debug.h"
#include "../value/value.h"


void disassembleChunk(Chunk* chunk , const char* name){
    printf("== %s ==\n" , name);

    for (int offset = 0 ; offset<chunk->count ;){
        offset = disassembleInstruction(chunk , offset);
    }
}

static int simpleInstruction(const char* name , int offset){
    printf("%s\n" , name);
    return offset +1;
}

static int constantInstruction(const char* name , Chunk* chunk , int offset){
    uint8_t constantIndex = chunk->code[offset+1];
    printf("%16s %4d" , name , constantIndex);
    printValue(chunk->constants.value[constantIndex]);
    printf("\n");
    
}

static int getLine(Chunk* chunk , int InstructionIndex){
    int offset = 0;
    for(int i=0 ; i<chunk->lineCount;i++){
        offset+=chunk->lineRuns[i];
        if(InstructionIndex<offset){
            return chunk->lines[i];
        }
    }
    return -1;
}

int disassembleInstruction(Chunk* chunk , int offset){
    printf("%04d " , offset); //padding ont the left with zeroes eg:- 000(offset->0) = 0000
    int line = getLine(chunk , offset);
    int prev = offset>0?getLine(chunk , offset-1) : -1;
    if (line == prev ){
        printf("   | ");
    }
    else{
        printf("%4d" , line);
    }


    uint8_t instruction = chunk->code[offset];
    switch(instruction) {
        case OP_CONSTANT:
            return constantInstruction("OP_CONSTANT" , chunk , offset);
        case OP_ADD:
            return simpleInstruction("OP_ADD" , offset);
        case OP_SUBTRACT:
            return simpleInstruction("OP_SUBTRACT" , offset);
        case OP_MULTIPLY:
            return simpleInstruction("OP_MULTIPLY" , offset);
        case OP_DIVIDE:
            return simpleInstruction("OP_DIVIDE" , offset);
        case OP_NEGATE:
            return simpleInstruction("OP_NEGATE" , offset);
        case OP_RETURN:
            return simpleInstruction("OP_RETURN" , offset);
        default:
            printf("UNKNOWN opcode %d\n" , instruction);
            return offset+1;
    }
}