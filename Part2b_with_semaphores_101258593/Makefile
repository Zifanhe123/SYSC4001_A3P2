CC      = gcc
CFLAGS  = -Wall -O2
LDFLAGS = -pthread      # important for semaphores on many systems

OBJS = main.o shared.o ta.o

all: marker_101258593_part2b

marker_101258593_part2b: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

main.o: main.c common.h shared.h
shared.o: shared.c common.h shared.h
ta.o: ta.c common.h

clean:
	rm -f *.o marker_101258593_part2b
