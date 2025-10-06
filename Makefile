calc: main.c src/fetch_decode.c src/execute.c src/registers.c
	gcc -c main.c -o main.o
	gcc -c src/fetch_decode.c -o fetch_decode.o
	gcc -c src/execute.c -o execute.o
	gcc -c src/registers.c -o registers.o
	gcc -o calc main.o fetch_decode.o execute.o registers.o

clean:
	rm -f calc test_registers test_execute
	rm -f *.o src/*.o tests/*.o *~