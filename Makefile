CFLAGS = -std=c11 -Wall -Wextra
OBJS = src/main.o src/stack.o src/sort.o src/io_utils.o

.PHONY: all clean 

all: lab3.exe

lab3.exe: $(OBJS)
	gcc $(CFLAGS) -o lab3.exe $(OBJS) 

src/main.o: src/main.c src/stack.h src/sort.h src/io_utils.h
	gcc $(CFLAGS) -c src/main.c -o src/main.o 

src/stack.o: src/stack.c src/stack.h
	gcc $(CFLAGS) -c src/stack.c -o src/stack.o

src/sort.o: src/sort.c src/sort.h src/stack.h
	gcc $(CFLAGS) -c src/sort.c -o src/sort.o

src/io_utils.o: src/io_utils.c src/io_utils.h src/stack.h
	gcc $(CFLAGS) -c src/io_utils.c -o src/io_utils.o

clean: 
	del /Q lab3.exe src\*.o 


