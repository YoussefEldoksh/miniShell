## you have command.cc command.h tokenizer.cc tokenizer.h you need compile them and link
## them to one object file called  : "myshell" 
## so we should run make , that will create our object myshell ,
## ./myshell should run your application 

CC = g++
SOURCES = command.cc tokenizer.cc
OUTPUT = myshell

all: 
	$(CC) $(CFLAGS) $(SOURCES) -o $(OUTPUT)
clean:
	rm -f $(OUTPUT) *.o
test:
