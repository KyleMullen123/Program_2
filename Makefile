.PHONY: all
all: program_2

	gcc -Wall program_2.c -g -o program_2 


.PHONY: clean
clean:
	rm -f program_2

