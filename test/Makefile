CFLAGS = -std=c99 -Wall -Wextra -O2 -I../src
FIZIK = ../src/zaman.c ../src/gezegen.c ../src/voyager.c ../src/voyager_veri.c ../src/olaylar.c

test_fizik: test_fizik.c $(FIZIK)
	gcc $(CFLAGS) -o $@ $^ -lm
