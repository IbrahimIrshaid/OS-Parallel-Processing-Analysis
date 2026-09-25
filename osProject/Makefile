CC      = gcc
CFLAGS  = -O2 -Wall

all: main naive mp mth

main: main.c
	$(CC) $(CFLAGS) -o $@ $<

naive: naive.c
	$(CC) $(CFLAGS) -o $@ $<

mp: mp.c
	$(CC) $(CFLAGS) -o $@ $<

mth: mth.c
	$(CC) $(CFLAGS) -pthread -o $@ $<

clean:
	rm -f main naive mp mth

.PHONY: all clean
