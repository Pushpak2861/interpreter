
all: final

final: main.o chunk.o memory.o debug.o value.o vm.o
	@echo "linking complete"
	@gcc main.o chunk.o memory.o debug.o value.o vm.o -o main

main.o: main.c common.h ./chunk/chunk.h ./debug/debug.h
	@echo "Compiling main file"
	@gcc -c main.c

chunk.o: ./chunk/chunk.c common.h ./chunk/chunk.h ./memory/memory.h ./value/value.h
	@echo "compiling chunk file"
	@gcc -c ./chunk/chunk.c

memory.o: ./memory/memory.c common.h ./memory/memory.h 
	@echo "compiling memory file"
	@gcc -c ./memory/memory.c

debug.o: ./debug/debug.c ./debug/debug.h common.h ./chunk/chunk.h ./value/value.h
	@echo "compiling debug file"
	@gcc -c ./debug/debug.c

value.o: ./value/value.c ./value/value.h common.h ./memory/memory.h
	@echo "compiling value file"
	@gcc -c ./value/value.c

vm.o: ./vm/vm.h common.h ./chunk/chunk.h ./value/value.h ./debug/debug.h
	@echo "compiling vm file"
	@gcc -c ./vm/vm.c


clean:
	@echo "cleaning the object files"
	@rm -f *.o main 


# SO THE NAME IN LEFT HAND SIDES ARE TARGET SO WHEN YOU DO MAKE all
# ALL'S DEPENDENT IS FINAL THE SYSTEM CHECKS FINAL IN FINAL DEPENDENCIES IT HAS OBJECT FILES
# NEXT IT CHECKS THE OBJECTS FILES AND CREATE THEM USING GCC -C COMMAND AND USING ITS CORRESPONDING C FILE
# SO WHEN ALL THE OBJECT FILES ARE CREATED IT RETURNS THE OBJECT FILES TO FINAL AND CREATE THE EXECUTABLE FILE
