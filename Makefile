CC = gcc
CFLAGS = -Wall -Wextra -O2

all: hexdump reverse prun pipe2 worker timeserver timeclient echoserver echoclient

hexdump: hexdump.c
	$(CC) $(CFLAGS) hexdump.c -o hexdump

reverse: reverse.c
	$(CC) $(CFLAGS) reverse.c -o reverse

prun: prun.c
	$(CC) $(CFLAGS) prun.c -o prun

pipe2: pipe2.c
	$(CC) $(CFLAGS) pipe2.c -o pipe2

worker: worker.c
	$(CC) $(CFLAGS) worker.c -o worker

timeserver: timeserver.c
	$(CC) $(CFLAGS) timeserver.c -o timeserver

timeclient: timeclient.c
	$(CC) $(CFLAGS) timeclient.c -o timeclient

echoserver: echoserver.c
	$(CC) $(CFLAGS) echoserver.c -o echoserver

echoclient: echoclient.c
	$(CC) $(CFLAGS) echoclient.c -o echoclient

clean:
	rm -f hexdump reverse prun pipe2 worker timeserver timeclient echoserver echoclient
