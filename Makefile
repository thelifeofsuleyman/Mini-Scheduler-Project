CC = gcc
CFLAGS = -Wall -Wextra -g
LDLIBS = 
OBJS = src/main.o src/sched.o src/processor.o src/sorting.o src/workload.o

.PHONY: all clean

all: src/sched


src/sched: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

src/main.o: src/main.c src/workload.h src/sched.h
src/sched.o: src/sched.c src/sched.h src/processor.h src/sorting.h
src/processor.o: src/processor.c src/processor.h src/sorting.h
src/sorting.o: src/sorting.c src/sorting.h src/workload.h
src/workload.o: src/workload.c src/workload.h

clean:
	rm -f src/*.o src/sched
