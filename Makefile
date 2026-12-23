CFLAGS = -std=c11 -Wall -Wextra
OBJS = src/main.o src/stack.o

.PHONY: all clean 

all: lab3.exe

lab3.exe: $(OBJS)
	gcc $(CFLAGS) -o lab3.exe $(OBJS) 

src/main.o: src/main.c src/stack.h
	gcc $(CFLAGS) -c src/main.c -o src/main.o 

src/stack.o: src/stack.c src/stack.h
	gcc $(CFLAGS) -c src/stack.c -o src/stack.o

clean: 
	del /Q lab3.exe src\*.o 


