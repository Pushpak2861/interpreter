#include "common.h"
#include "chunk/chunk.h"
#include "debug/debug.h"
#include "vm/vm.h"


static char* readFile(const char* path){
    FILE* file = fopen(path , "rb"); // rb-> binary file to read
    //move 0 bytes from end(SEEK_END)
    fseek(file , 0L ,SEEK_END); // so now the file pointer pointing to the end of the file
    size_t fsize = ftell(file); // since the file pointing to last the size equals to the total number of files
    fseek(file,0L , SEEK_SET); // set the sile  pointer to begining

    char* buffer = (char*)malloc(fsize+1);
    size_t bytesRead = fread(buffer , sizeof(char) ,fsize, file);
    buffer[bytesRead]="\0";

    fclose(file);
    return buffer;
    
}

static void runfile(const char* path){

    char* source = readFile(path);
    InterpretResult result = interpret(source);
    free(source);
}

int main(int argc , char *argv[]){

    initVM();

    if(argc == 1){
        repl();
    }else if (argc == 2){
        runFile(argv[1]);
    }else{
        fprintf(stderr, "Usage: clox [path]\n");
        exit(64); // exit code 64–78 are often used for command-line usage errors
        //A “usage error” means that the user ran the program incorrectly for example, they didn’t provide the right number of arguments or used invalid options when running a command.
    }

    freeVM();
    return 0;
}