# AsmBox - 16-bit Register Machine

asmbox: main.c src/fetch_decode.c src/execute.c src/registers.c
	gcc -c main.c -o main.o
	gcc -c src/fetch_decode.c -o fetch_decode.o
	gcc -c src/execute.c -o execute.o
	gcc -c src/registers.c -o registers.o
	gcc -o asmbox main.o fetch_decode.o execute.o registers.o

test_registers: tests/test_registers.c src/registers.c
	gcc -c tests/test_registers.c -o test_registers.o
	gcc -c src/registers.c -o registers.o
	gcc -o test_registers test_registers.o registers.o
	./test_registers

test_execute: tests/test_execute.c src/execute.c src/registers.c
	gcc -c tests/test_execute.c -o test_execute.o
	gcc -c src/execute.c -o execute.o
	gcc -c src/registers.c -o registers.o
	gcc -o test_execute test_execute.o execute.o registers.o
	./test_execute

test_fetch_decode: tests/test_fetch_decode.c src/fetch_decode.c src/execute.c src/registers.c
	gcc -c tests/test_fetch_decode.c -o test_fetch_decode.o
	gcc -c src/fetch_decode.c -o fetch_decode.o
	gcc -c src/execute.c -o execute.o
	gcc -c src/registers.c -o registers.o
	gcc -o test_fetch_decode test_fetch_decode.o fetch_decode.o execute.o registers.o
	./test_fetch_decode

test_all: test_registers test_execute test_fetch_decode

clean:
	rm -f asmbox test_registers test_execute test_fetch_decode *.o