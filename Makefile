CFLAGS = -std=c11 -Wall -Wextra
OBJS = src/main.o 

.PHONY: all clean 

all: lab3.exe

lab3.exe: $(OBJS)
	gcc $(CFLAGS) -o lab3.exe $(OBJS) 

src/main.o: src/main.c
	gcc $(CFLAGS) -c src/main.c -o src/main.o 

clean: 
	del /Q lab3.exe src\*.o 


