CC = gcc
CFLAGS = -Wall -O2 -fopenmp
TARGETS = run

all: $(TARGETS)

5a: tutorial_5a.c
	$(CC) $(CFLAGS) -o tutorial_5a tutorial_5a.c
	./tutorial_5a

5b: 5a tutorial_5b.c
	$(CC) $(CFLAGS) $(CFLAGS) -o tutorial_5b tutorial_5b.c
	./tutorial_5b

run: 5b
	python3 plot_CG.py

clean:
	rm -f tutorial_5a tutorial_5b *.txt
	rm -f tutorial_5a tutorial_5b *.o
