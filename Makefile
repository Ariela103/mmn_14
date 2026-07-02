CC = gcc

CFLAGS = -Wall -ansi -pedantic -Iheaders

OBJS = main.o assembler.o parser.o symbol_table.o instruction.o encoder.o pre_assembler.o

assembler: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o assembler.exe

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

assembler.o: assembler.c
	$(CC) $(CFLAGS) -c assembler.c

parser.o: parser.c
	$(CC) $(CFLAGS) -c parser.c

symbol_table.o: symbol_table.c
	$(CC) $(CFLAGS) -c symbol_table.c

instruction.o: instruction.c
	$(CC) $(CFLAGS) -c instruction.c

encoder.o: encoder.c
	$(CC) $(CFLAGS) -c encoder.c

pre_assembler.o: pre_assembler.c
	$(CC) $(CFLAGS) -c pre_assembler.c

clean:
	del /Q *.o *.exe