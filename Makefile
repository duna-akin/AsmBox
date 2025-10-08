calc: main.c src/fetch_decode.c src/execute.c src/registers.c
	gcc -c main.c -o main.o
	gcc -c src/fetch_decode.c -o fetch_decode.o
	gcc -c src/execute.c -o execute.o
	gcc -c src/registers.c -o registers.o
	gcc -o calc main.o fetch_decode.o execute.o registers.o

test_registers: tests/test_registers.c src/registers.c include/registers.h
	gcc -c tests/test_registers.c -o test_registers.o
	gcc -c src/registers.c -o registers.o
	gcc -o test_registers test_registers.o registers.o
	./test_registers

clean:
	rm -f calc test_registers test_execute asm-dabble/asem
	rm -f *.o src/*.o tests/*.o asm-dabble/*.o *~