#include "vm.h"
#include "../debug/debug.h"

VM vm;

static void resetStack(){
    // vm.stack also can be &stack[0] beacuse variable of the array is decays into pointer pointing to the first element of the array
    vm.stackTop = vm.stack;
}

void initVM(){
    resetStack();
}

void push(Value value){
    *vm.stackTop = value;
    vm.stackTop++;
}

Value pop(){
    vm.stackTop--;
    return *vm.stackTop;
}

static InterpretResult run(){
    // macros are used when single expression or statement is needed
    #define READ_BYTE() (*vm.ip++) //vm.ip holds the address *vm.ip gets the address similar to vm.ip[0] but once returned the value
    //inorder to increment the chunk.code existing inside vm.ip we use *vm.ip++
    #define READ_CONSTANT() (vm.chunk->constants.value[READ_BYTE()])
    // use paranthesis () when there are statements in macros like above one
    //do not use when using statements or loops
    #define BINARY_OP(op)\
        do{\
            Value b = pop();\
            Value a = pop();\
            push(a op b);\
        }while(false) // loop runs exactly once when while(false) in do while loop


    for(;;){
        #ifdef DEBUG_TRACE_EXECUTION
            printf("              ");
            // vm.stack = &stack[0]=slot->0x1000 and vm.slackTop->0x1100
            for(Value* slot = vm.stack ; slot<vm.stackTop;slot++){
                printf("[ ");
                printValue(*slot);
                printf(" ]");
            }
            printf("\n");

            disassembleInstruction(vm.chunk , (int)(vm.ip - vm.chunk->code));
        
            #endif
        
        uint8_t instruction;
        switch(instruction = READ_BYTE()){
            case(OP_CONSTANT):{
                Value constant = READ_CONSTANT();
                push(constant);
                break;
            }

            case(OP_ADD): BINARY_OP(+); break;
            case(OP_SUBTRACT): BINARY_OP(-); break;
            case(OP_DIVIDE): BINARY_OP(/); break;
            case(OP_MULTIPLY):BINARY_OP(*);break;

            case(OP_NEGATE):
                push(-pop());
                break;
            case(OP_RETURN):{
                printValue(pop());
                printf("\n");
                return INTERPRET_OK;
            }
        }
    }
    #undef READ_CONSTANT
    #undef READ_BYTE
    #undef BINARY_OP
    
}


InterpretResult interpret(Chunk* chunk){
    vm.chunk = chunk;
    //ip -> Instruction Pointer or Program Counter
    vm.ip = vm.chunk->code; //just for clarity and internal usage we use vm.chunk->code even chunk->code is good
    return run();
}

void freeVM(){}


static void repl(){
    char line[1024];
    for(;;){
        printf("> ");

        if(!fgets(line , sizeof(line) , stdin)){
            printf("\n");
            break;
        }

        interpret(line);

    }
}