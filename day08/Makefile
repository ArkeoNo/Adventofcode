run: main
	./main input.txt

main: main.c
	gcc -O2 -Wall -o main main.c -lm

clean:
	rm -f main

.PHONY: run clean